VERSION 5.00
Begin VB.Form Form1 
   Caption         =   "Form1"
   ClientHeight    =   9945
   ClientLeft      =   120
   ClientTop       =   450
   ClientWidth     =   13620
   LinkTopic       =   "Form1"
   ScaleHeight     =   9945
   ScaleWidth      =   13620
   StartUpPosition =   3  'Windows Default
   Begin VB.HScrollBar SliderSmooth 
      Height          =   375
      Left            =   6240
      Max             =   100
      TabIndex        =   2
      Top             =   7320
      Width           =   4335
   End
   Begin VB.CommandButton Command1 
      Caption         =   "Command1"
      Height          =   975
      Left            =   1200
      TabIndex        =   1
      Top             =   7320
      Width           =   1455
   End
   Begin VB.PictureBox Canvas 
      BackColor       =   &H00FFFFFF&
      Height          =   6615
      Left            =   120
      ScaleHeight     =   6555
      ScaleWidth      =   10995
      TabIndex        =   0
      Top             =   360
      Width           =   11055
   End
End
Attribute VB_Name = "Form1"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False

Private Sub Command1_Click()
    Dim Index As Integer
    Dim angle As Double
    Dim Value As Double
    Dim y1 As Integer, y2 As Integer
    angle = 0
    
    Canvas.Cls
    
    Canvas.PSet (0, Canvas.ScaleHeight / 2), RGB(0, 0, 0)
    
    For Index = 0 To Canvas.ScaleWidth Step 20
        Canvas.PSet (Index, y1)
        Value = Sin(angle * 3.141592 / 180#) * 2000# + (Rnd() * 1000 - 500)
        Canvas.Line -(Index, Canvas.ScaleHeight / 2 + Value), RGB(50, 50, 50)
        y1 = Canvas.ScaleHeight / 2 + Value
        Value = Do_DOFSmooth(Value)
        Canvas.PSet (Index, y2)
        Canvas.Line -(Index, Canvas.ScaleHeight / 2 + Value), RGB(255, 0, 0)
        y2 = Canvas.ScaleHeight / 2 + Value
        angle = angle + (Rnd() * 20 - 10)
        If angle >= 360 Then angle = 0
    Next
End Sub

Private Function Do_DOFSmooth(Value As Double)
    Static prevvalue As Double
    Dim LF_K1  As Double, LPF As Double
    
    
    LF_K1 = (100# - SliderSmooth.Value) / 100#

    LPF = prevvalue * (1# - LF_K1) + Value * LF_K1
    prevvalue = LPF
    Do_DOFSmooth = LPF
End Function

