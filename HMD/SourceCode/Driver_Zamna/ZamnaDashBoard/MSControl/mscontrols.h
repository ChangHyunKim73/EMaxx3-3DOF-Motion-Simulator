#pragma once
#ifndef __MSCONTROLS_H
#define __MSCONTROLS_H

//
// MAEUL SOFT Inc. GUI Component Works 2.0 for VS2015
// Date : 2016/07/15
// Developer : Kim Chang Hyun
// http://maeulsoft.com  chkim@maeulsoft.com
// You cann't use this components without Maeulsoft's 'license agreement'
//

#include "inimanager.h"
#include "message.h"
#include "msbutton.h"
#include "msbutton8.h"
#include "mscheckbox.h"
#include "msdialog.h"
#include "mseditbox.h"
#include "msgroupbox.h"
#include "msimage.h"
#include "mskeyboard.h"
#include "mslabel.h"
#include "MSMsgBoxDialog.h"
#include "mspanel.h"
#include "mspicturebox.h"
#include "msprogressctrl.h"
#include "msradiobutton.h"
#include "mssliderctrl.h"
#include "msssegment.h"
#include "mstabctrl.h"
#include "mstabpage.h"
#include "mstenkey.h"
#include "msjedectray.h"
#include "msftpconnection.h"
#include "mschart.h"
#include "msfile.h"
#include "msplot.h"
#include "msgerber.h"
#include "msdxf.h"
#include "mslistbox.h"
#include "mscombobox.h"
#include "msvirtualgrid.h"


#define IDI_ICONCANCEL                  3008
#define IDI_ICONINFO                    3009
#define IDI_ICONOK                      3010
#define IDI_ICONALARM                   3011
#define IDI_ICONBACK                    3012
#define IDI_ICONCALC                    3013
#define IDI_ICONCAMERA                  3014
#define IDI_ICONCLOSE                   3015
#define IDI_ICONDELETE                  3016
#define IDI_ICONENGINEER                3017
#define IDI_ICONFOLDER                  3018
#define IDI_ICONHISTORY                 3019
#define IDI_ICONORIGIN                  3020
#define IDI_ICONCHANGETRAY              3021
#define IDI_ICONSAFETY                  3022
#define IDI_ICONTEACHING                3023
#define IDI_ICONINITIAL                 3024
#define IDI_ICONJOGCLOSE                3025
#define IDI_ICONJOGDOWN                 3026
#define IDI_ICONLEFT                    3027
#define IDI_ICONJOGLEFT                 3027
#define IDI_ICONJOGOPEN                 3028
#define IDI_ICONJOGRIGHT                3029
#define IDI_ICONJOGUP                   3030
#define IDI_ICONJOGCLOSE_VERT           3031
#define IDI_ICONJOGOPEN_VERT            3032
#define IDI_ICONLOADTRAY                3033
#define IDI_ICONLOCK                    3034
#define IDI_ICONLOCK_LARGE              3035
#define IDI_ICONMAINT                   3036
#define IDI_ICONLSTMSG                  3037
#define IDI_ICONMOVEPOS                 3038
#define IDI_ICONLSTWARN                 3039
#define IDI_ICONNEW                     3040
#define IDI_ICONOPEN                    3041
#define IDI_ICONRECIPE                  3042
#define IDI_ICONRESET                   3043
#define IDI_ICONSAVE                    3044
#define IDI_ICONSAVEAS                  3045
#define IDI_ICONCONNECTTEST             3046
#define IDI_ICONSETPOS                  3047
#define IDI_ICONSETUP                   3048
#define IDI_ICONSPIN_DOWN               3049
#define IDI_ICONSPIN_UP                 3050
#define IDI_ICONSTART                   3051
#define IDI_ICONSTOP                    3052
#define IDI_ICONTEACH                   3053
#define IDI_ICONTOWER                   3054
#define IDI_ICONUSER                    3055

#ifdef _WIN64
#pragma comment( lib , "mscontrol/mscontrols.lib")
#else
#pragma comment( lib , "mscontrol/mscontrols_win32.lib")
#endif

#endif