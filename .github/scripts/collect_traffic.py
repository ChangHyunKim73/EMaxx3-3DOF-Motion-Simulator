#!/usr/bin/env python3
"""Collect GitHub traffic statistics and keep their history in CSV files.

GitHub keeps traffic data (views, clones, referring sites, popular content) for 14 days only.
.github/workflows/traffic-stats.yml runs this script once a day and stores the result on the
traffic-stats branch, so the history is not lost.

Usage:   collect_traffic.py <output-dir>
Env:     GITHUB_REPOSITORY  owner/name (set by GitHub Actions)
         TRAFFIC_TOKEN      fine-grained token with "Administration: Read-only" access to the repository

Files written to <output-dir>:
  views.csv      date, views, unique_visitors          (one row per day, kept forever)
  clones.csv     date, clones, unique_cloners          (one row per day, kept forever)
  referrers.csv  snapshot_date, referrer, views_14d, unique_14d
  paths.csv      snapshot_date, path, title, views_14d, unique_14d
  repo.csv       date, stars, forks, watchers, open_issues, release_downloads
  releases.csv   snapshot_date, tag, asset, downloads
  README.md / README.ko.md   summary tables (English / Korean)
"""
import csv
import datetime
import json
import os
import sys
import urllib.error
import urllib.request

API = "https://api.github.com"


def fail(message):
    """Stop with an error that GitHub Actions shows as an annotation on the run page."""
    print("::error title=Traffic stats::" + message.replace("\n", " "))
    sys.exit(1)


def get(path, token):
    request = urllib.request.Request(API + path, headers={
        "Accept": "application/vnd.github+json",
        "Authorization": "Bearer " + token,
        "X-GitHub-Api-Version": "2022-11-28",
        "User-Agent": "traffic-stats-workflow",
    })
    try:
        with urllib.request.urlopen(request, timeout=30) as response:
            return json.load(response)
    except urllib.error.HTTPError as error:
        body = error.read().decode("utf-8", "replace")[:300]
        fail(f"GitHub API {path} failed: HTTP {error.code} {body}\n"
                 "Check that the TRAFFIC_TOKEN secret exists, has not expired, and has "
                 "'Administration: Read-only' access to this repository.")


def read_csv(path):
    if not os.path.exists(path):
        return []
    with open(path, newline="", encoding="utf-8") as f:
        return list(csv.DictReader(f))


def write_csv(path, fields, rows):
    with open(path, "w", newline="", encoding="utf-8") as f:
        writer = csv.DictWriter(f, fieldnames=fields, lineterminator="\n")
        writer.writeheader()
        writer.writerows(rows)


def merge_daily(path, fields, items, count_key, unique_key):
    """Merge the API's per-day items into a CSV keyed by date.

    A day can appear in several runs (the API window is 14 days, and today is still counting),
    so the larger value wins."""
    rows = {r["date"]: r for r in read_csv(path)}
    for item in items:
        day = item["timestamp"][:10]
        old = rows.get(day, {fields[1]: 0, fields[2]: 0})
        rows[day] = {
            "date": day,
            fields[1]: max(int(old[fields[1]]), int(item[count_key])),
            fields[2]: max(int(old[fields[2]]), int(item[unique_key])),
        }
    ordered = [rows[d] for d in sorted(rows)]
    write_csv(path, fields, ordered)
    return ordered


def replace_snapshot(path, fields, key, today, new_rows):
    """Replace today's rows of a snapshot CSV, keeping earlier snapshots."""
    rows = [r for r in read_csv(path) if r[key] != today] + new_rows
    write_csv(path, fields, rows)


def table(header, rows):
    lines = ["| " + " | ".join(header) + " |", "|" + "---|" * len(header)]
    lines += ["| " + " | ".join(str(c) for c in row) + " |" for row in rows]
    return "\n".join(lines)


def write_summary(out, repo, now, views, clones, views_api, clones_api, referrers, paths, info, downloads):
    first = min([r["date"] for r in views + clones] or [now[:10]])
    total_views = sum(int(r["views"]) for r in views)
    total_clones = sum(int(r["clones"]) for r in clones)
    by_day = {}
    for r in views:
        by_day.setdefault(r["date"], ["0", "0", "0", "0"])[0:2] = [r["views"], r["unique_visitors"]]
    for r in clones:
        by_day.setdefault(r["date"], ["0", "0", "0", "0"])[2:4] = [r["clones"], r["unique_cloners"]]
    recent = [[d] + by_day[d] for d in sorted(by_day, reverse=True)[:30]]
    top_ref = [[r["referrer"], r["count"], r["uniques"]] for r in referrers[:10]]
    top_paths = [[f"`{p['path']}`", p["count"], p["uniques"]] for p in paths[:10]]

    texts = {
        "en": {
            "file": "README.md", "switch": "**English** | [한국어](README.ko.md)",
            "title": f"Traffic statistics — {repo}",
            "intro": (f"Collected daily by `.github/workflows/traffic-stats.yml` on the `main` branch. "
                      f"Tracking since {first}, last updated {now} (UTC). Raw data is in the CSV files of this branch."),
            "totals": "Totals since tracking started", "metric": "Metric", "value": "Value",
            "rows": [("Page views", total_views), ("Git clones", total_clones),
                     ("Stars", info["stargazers_count"]), ("Forks", info["forks_count"]),
                     ("Watchers", info["subscribers_count"]), ("Release downloads", downloads)],
            "last14": "Last 14 days (as reported by GitHub)",
            "rows14": [("Views / unique visitors", f"{views_api['count']} / {views_api['uniques']}"),
                       ("Clones / unique cloners", f"{clones_api['count']} / {clones_api['uniques']}")],
            "daily": "Daily (last 30 days)",
            "dhead": ["Date", "Views", "Unique visitors", "Clones", "Unique cloners"],
            "ref": "Top referring sites (last 14 days)", "rhead": ["Site", "Views", "Unique"],
            "paths": "Popular content (last 14 days)", "phead": ["Path", "Views", "Unique"],
            "note": ("Download ZIP is not counted as a clone, and daily unique counts cannot be added up "
                     "into unique people, because the same person can visit on several days."),
        },
        "ko": {
            "file": "README.ko.md", "switch": "[English](README.md) | **한국어**",
            "title": f"방문 통계 — {repo}",
            "intro": (f"`main` 브랜치의 `.github/workflows/traffic-stats.yml`이 매일 수집합니다. "
                      f"{first}부터 기록, 마지막 갱신 {now}(UTC). 원본 데이터는 이 브랜치의 CSV 파일에 있습니다."),
            "totals": "기록 시작 이후 합계", "metric": "항목", "value": "값",
            "rows": [("페이지 조회", total_views), ("Git 클론", total_clones),
                     ("Star", info["stargazers_count"]), ("Fork", info["forks_count"]),
                     ("Watch", info["subscribers_count"]), ("릴리스 다운로드", downloads)],
            "last14": "최근 14일 (GitHub 집계)",
            "rows14": [("조회 / 순 방문자", f"{views_api['count']} / {views_api['uniques']}"),
                       ("클론 / 순 클론 사용자", f"{clones_api['count']} / {clones_api['uniques']}")],
            "daily": "일별 (최근 30일)",
            "dhead": ["날짜", "조회", "순 방문자", "클론", "순 클론 사용자"],
            "ref": "유입 사이트 (최근 14일)", "rhead": ["사이트", "조회", "순 방문자"],
            "paths": "많이 본 페이지 (최근 14일)", "phead": ["경로", "조회", "순 방문자"],
            "note": ("Download ZIP으로 받은 것은 클론에 포함되지 않습니다. 같은 사람이 여러 날 방문할 수 있어서 "
                     "일별 순 방문자를 더한 값은 실제 인원보다 많습니다."),
        },
    }
    for t in texts.values():
        parts = [t["switch"], "", f"# {t['title']}", "", t["intro"], "",
                 f"## {t['totals']}", "", table([t["metric"], t["value"]], t["rows"]), "",
                 f"## {t['last14']}", "", table([t["metric"], t["value"]], t["rows14"]), "",
                 f"## {t['daily']}", "", table(t["dhead"], recent), ""]
        if top_ref:
            parts += [f"## {t['ref']}", "", table(t["rhead"], top_ref), ""]
        if top_paths:
            parts += [f"## {t['paths']}", "", table(t["phead"], top_paths), ""]
        parts += [f"> {t['note']}", ""]
        with open(os.path.join(out, t["file"]), "w", encoding="utf-8", newline="\n") as f:
            f.write("\n".join(parts))


def main(argv):
    if len(argv) != 2:
        fail("usage: collect_traffic.py <output-dir>")
    out = argv[1]
    repo = os.environ.get("GITHUB_REPOSITORY", "")
    token = os.environ.get("TRAFFIC_TOKEN", "")
    if not repo or not token:
        fail("TRAFFIC_TOKEN is empty. Add the TRAFFIC_TOKEN repository secret "
             "(Settings > Secrets and variables > Actions > New repository secret).")
    os.makedirs(out, exist_ok=True)
    now = datetime.datetime.now(datetime.timezone.utc).strftime("%Y-%m-%d %H:%M")
    today = now[:10]

    base = f"/repos/{repo}"
    views_api = get(f"{base}/traffic/views?per=day", token)
    clones_api = get(f"{base}/traffic/clones?per=day", token)
    referrers = get(f"{base}/traffic/popular/referrers", token)
    paths = get(f"{base}/traffic/popular/paths", token)
    info = get(base, token)
    releases = get(f"{base}/releases?per_page=100", token)

    views = merge_daily(os.path.join(out, "views.csv"), ["date", "views", "unique_visitors"],
                        views_api.get("views", []), "count", "uniques")
    clones = merge_daily(os.path.join(out, "clones.csv"), ["date", "clones", "unique_cloners"],
                         clones_api.get("clones", []), "count", "uniques")
    replace_snapshot(os.path.join(out, "referrers.csv"),
                     ["snapshot_date", "referrer", "views_14d", "unique_14d"], "snapshot_date", today,
                     [{"snapshot_date": today, "referrer": r["referrer"], "views_14d": r["count"],
                       "unique_14d": r["uniques"]} for r in referrers])
    replace_snapshot(os.path.join(out, "paths.csv"),
                     ["snapshot_date", "path", "title", "views_14d", "unique_14d"], "snapshot_date", today,
                     [{"snapshot_date": today, "path": p["path"], "title": p["title"], "views_14d": p["count"],
                       "unique_14d": p["uniques"]} for p in paths])
    assets = [{"snapshot_date": today, "tag": rel["tag_name"], "asset": a["name"], "downloads": a["download_count"]}
              for rel in releases for a in rel.get("assets", [])]
    replace_snapshot(os.path.join(out, "releases.csv"), ["snapshot_date", "tag", "asset", "downloads"],
                     "snapshot_date", today, assets)
    downloads = sum(a["downloads"] for a in assets)
    replace_snapshot(os.path.join(out, "repo.csv"),
                     ["date", "stars", "forks", "watchers", "open_issues", "release_downloads"], "date", today,
                     [{"date": today, "stars": info["stargazers_count"], "forks": info["forks_count"],
                       "watchers": info["subscribers_count"], "open_issues": info["open_issues_count"],
                       "release_downloads": downloads}])

    write_summary(out, repo, now, views, clones, views_api, clones_api, referrers, paths, info, downloads)
    print(f"views 14d={views_api['count']} clones 14d={clones_api['count']} "
          f"stars={info['stargazers_count']} forks={info['forks_count']}")


if __name__ == "__main__":
    main(sys.argv)
