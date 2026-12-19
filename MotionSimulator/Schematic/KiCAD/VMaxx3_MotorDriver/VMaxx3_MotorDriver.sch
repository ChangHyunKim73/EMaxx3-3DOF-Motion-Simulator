EESchema Schematic File Version 4
LIBS:VMaxx3_MotorDriver-cache
EELAYER 30 0
EELAYER END
$Descr A4 11693 8268
encoding utf-8
Sheet 1 1
Title ""
Date ""
Rev ""
Comp ""
Comment1 ""
Comment2 ""
Comment3 ""
Comment4 ""
$EndDescr
Text Notes 900  1400 0    50   ~ 0
LM5160 (FET Driver with Programing DEAD TIME)\nLM2665\n\nMCU : ATMEGA88PA-AU\n\nBSC010N04LS (POWER-MOSFET for 25A MOTOR)\nFET Current = Motor Current * 2\n(FET Current 50A = 25A * 2)\nFET Peak Current  = Motor Current * 4\n(FET Current 100A = 25A * 4)
$Comp
L Driver_FET:HIP4081A U?
U 1 1 5E1EF10B
P 3900 3700
F 0 "U?" H 4050 2950 50  0000 C CNN
F 1 "HIP4081A" H 4150 2850 50  0000 C CNN
F 2 "" H 3850 3850 50  0001 C CIN
F 3 "http://www.intersil.com/content/dam/Intersil/documents/hip4/hip4080a.pdf" H 3850 3300 50  0001 C CNN
	1    3900 3700
	1    0    0    -1  
$EndComp
$Comp
L Transistor_FET:BSC037N08NS5 Q?
U 1 1 5E1EFC2A
P 5350 3500
F 0 "Q?" H 5556 3546 50  0000 L CNN
F 1 "BSC037N08NS5" H 5556 3455 50  0000 L CNN
F 2 "Package_TO_SOT_SMD:TDSON-8-1" H 5550 3425 50  0001 L CIN
F 3 "http://www.infineon.com/dgdl/Infineon-BSC037N08NS5-DS-v02_00-EN.pdf?fileId=5546d4624ad04ef9014ae9ad3b8e1c33" V 5350 3500 50  0001 L CNN
	1    5350 3500
	1    0    0    -1  
$EndComp
$Comp
L Transistor_FET:BSC037N08NS5 Q?
U 1 1 5E204294
P 5350 4200
F 0 "Q?" H 5556 4246 50  0000 L CNN
F 1 "BSC037N08NS5" H 5556 4155 50  0000 L CNN
F 2 "Package_TO_SOT_SMD:TDSON-8-1" H 5550 4125 50  0001 L CIN
F 3 "http://www.infineon.com/dgdl/Infineon-BSC037N08NS5-DS-v02_00-EN.pdf?fileId=5546d4624ad04ef9014ae9ad3b8e1c33" V 5350 4200 50  0001 L CNN
	1    5350 4200
	1    0    0    -1  
$EndComp
$Comp
L Transistor_FET:BSC037N08NS5 Q?
U 1 1 5E20A550
P 6400 3500
F 0 "Q?" H 6250 3450 50  0000 L CNN
F 1 "BSC037N08NS5" H 5750 3350 50  0000 L CNN
F 2 "Package_TO_SOT_SMD:TDSON-8-1" H 6600 3425 50  0001 L CIN
F 3 "http://www.infineon.com/dgdl/Infineon-BSC037N08NS5-DS-v02_00-EN.pdf?fileId=5546d4624ad04ef9014ae9ad3b8e1c33" V 6400 3500 50  0001 L CNN
	1    6400 3500
	-1   0    0    -1  
$EndComp
$Comp
L Transistor_FET:BSC037N08NS5 Q?
U 1 1 5E20A556
P 6400 4200
F 0 "Q?" H 6250 4100 50  0000 L CNN
F 1 "BSC037N08NS5" H 5800 4000 50  0000 L CNN
F 2 "Package_TO_SOT_SMD:TDSON-8-1" H 6600 4125 50  0001 L CIN
F 3 "http://www.infineon.com/dgdl/Infineon-BSC037N08NS5-DS-v02_00-EN.pdf?fileId=5546d4624ad04ef9014ae9ad3b8e1c33" V 6400 4200 50  0001 L CNN
	1    6400 4200
	-1   0    0    -1  
$EndComp
Wire Wire Line
	5150 3500 4400 3500
Wire Wire Line
	5050 4200 5050 3700
Wire Wire Line
	5450 3700 5450 3800
Wire Wire Line
	5150 4200 5050 4200
Wire Wire Line
	5150 3600 5150 3800
Wire Wire Line
	5150 3800 5450 3800
Connection ~ 5450 3800
Wire Wire Line
	5450 3800 5450 3900
Wire Wire Line
	6300 3300 6300 3200
Wire Wire Line
	6300 3200 5900 3200
Wire Wire Line
	5450 3200 5450 3300
Wire Wire Line
	6300 3700 6300 3750
Wire Wire Line
	4750 4100 4400 4100
Wire Wire Line
	4500 4300 4400 4300
Wire Wire Line
	6300 3750 6700 3750
Wire Wire Line
	6700 4800 4650 4800
Wire Wire Line
	4650 4200 4500 4200
Connection ~ 6300 3750
Wire Wire Line
	6300 3750 6300 4000
Wire Wire Line
	6600 3500 6800 3500
Wire Wire Line
	4500 4900 6800 4900
Wire Wire Line
	4950 4500 4950 3800
Wire Wire Line
	4850 4000 4850 4600
Wire Wire Line
	6300 4600 6300 4400
Wire Wire Line
	4400 4000 4850 4000
Wire Wire Line
	4400 3800 4950 3800
Wire Wire Line
	4400 3700 5050 3700
Wire Wire Line
	5450 4500 5450 4400
Wire Wire Line
	4950 4500 5450 4500
Wire Wire Line
	4750 4100 4750 4700
Wire Wire Line
	4650 4200 4650 4800
Wire Wire Line
	4500 4300 4500 4900
Wire Wire Line
	6600 4200 6600 4700
Wire Wire Line
	6700 3750 6700 4800
Wire Wire Line
	6800 3500 6800 4900
$Comp
L Device:R_Small_US R?
U 1 1 5E2404ED
P 5450 5450
F 0 "R?" H 5518 5496 50  0000 L CNN
F 1 "R_Small_US" H 5518 5405 50  0000 L CNN
F 2 "" H 5450 5450 50  0001 C CNN
F 3 "~" H 5450 5450 50  0001 C CNN
	1    5450 5450
	1    0    0    -1  
$EndComp
$Comp
L Device:R_Small_US R?
U 1 1 5E2413FB
P 6300 5450
F 0 "R?" H 6368 5496 50  0000 L CNN
F 1 "R_Small_US" H 6368 5405 50  0000 L CNN
F 2 "" H 6300 5450 50  0001 C CNN
F 3 "~" H 6300 5450 50  0001 C CNN
	1    6300 5450
	1    0    0    -1  
$EndComp
$Comp
L power:GND #PWR?
U 1 1 5E2464A8
P 5900 5750
F 0 "#PWR?" H 5900 5500 50  0001 C CNN
F 1 "GND" H 5905 5577 50  0001 C CNN
F 2 "" H 5900 5750 50  0001 C CNN
F 3 "" H 5900 5750 50  0001 C CNN
	1    5900 5750
	1    0    0    -1  
$EndComp
Wire Wire Line
	5450 5550 5450 5650
Wire Wire Line
	5450 5650 5900 5650
Wire Wire Line
	6300 5650 6300 5550
Wire Wire Line
	5900 5750 5900 5650
Connection ~ 5900 5650
Wire Wire Line
	5900 5650 6300 5650
$Comp
L Device:R_Small_US R?
U 1 1 5E24A941
P 4550 5400
F 0 "R?" V 4500 5200 50  0000 L CNN
F 1 "R_Small_US" V 4500 5500 50  0000 L CNN
F 2 "" H 4550 5400 50  0001 C CNN
F 3 "~" H 4550 5400 50  0001 C CNN
	1    4550 5400
	0    1    1    0   
$EndComp
$Comp
L Device:R_Small_US R?
U 1 1 5E24CCC7
P 4550 5600
F 0 "R?" V 4500 5400 50  0000 L CNN
F 1 "R_Small_US" V 4500 5700 50  0000 L CNN
F 2 "" H 4550 5600 50  0001 C CNN
F 3 "~" H 4550 5600 50  0001 C CNN
	1    4550 5600
	0    1    1    0   
$EndComp
Wire Wire Line
	6300 5100 6300 5350
$Comp
L Amplifier_Operational:LMV324 U?
U 1 1 5E250401
P 3950 5500
F 0 "U?" H 4150 5650 50  0000 C CNN
F 1 "LMV324" H 4100 5800 50  0000 C CNN
F 2 "" H 3900 5600 50  0001 C CNN
F 3 "http://www.ti.com/lit/ds/symlink/lmv324.pdf" H 4000 5700 50  0001 C CNN
	1    3950 5500
	-1   0    0    1   
$EndComp
Wire Wire Line
	5450 5300 5450 5350
Wire Wire Line
	4450 5400 4350 5400
Wire Wire Line
	4450 5600 4350 5600
$Comp
L power:GND #PWR?
U 1 1 5E25A174
P 3900 4600
F 0 "#PWR?" H 3900 4350 50  0001 C CNN
F 1 "GND" H 3905 4427 50  0001 C CNN
F 2 "" H 3900 4600 50  0001 C CNN
F 3 "" H 3900 4600 50  0001 C CNN
	1    3900 4600
	1    0    0    -1  
$EndComp
Wire Wire Line
	3900 4600 3900 4500
$Comp
L Device:CP_Small C?
U 1 1 5E25BDA6
P 4500 3350
F 0 "C?" H 4500 3450 50  0000 L CNN
F 1 "CP_Small" H 4500 3250 50  0000 L CNN
F 2 "" H 4500 3350 50  0001 C CNN
F 3 "~" H 4500 3350 50  0001 C CNN
	1    4500 3350
	1    0    0    -1  
$EndComp
$Comp
L Device:CP_Small C?
U 1 1 5E25FBD1
P 4650 3350
F 0 "C?" H 4650 3450 50  0000 L CNN
F 1 "CP_Small" H 4650 3250 50  0000 L CNN
F 2 "" H 4650 3350 50  0001 C CNN
F 3 "~" H 4650 3350 50  0001 C CNN
	1    4650 3350
	1    0    0    -1  
$EndComp
Wire Wire Line
	4400 3600 4650 3600
Wire Wire Line
	4650 3450 4650 3600
Connection ~ 4650 3600
Wire Wire Line
	4650 3600 5150 3600
Wire Wire Line
	4400 3200 4500 3200
Wire Wire Line
	4500 3200 4500 3250
Wire Wire Line
	4500 3450 4500 4200
Connection ~ 4500 4200
Wire Wire Line
	4500 4200 4400 4200
$Comp
L Device:D_Small_ALT D?
U 1 1 5E26722B
P 4500 2900
F 0 "D?" V 4550 2900 50  0000 R CNN
F 1 "D_Small_ALT" V 4450 2900 50  0000 R CNN
F 2 "" V 4500 2900 50  0001 C CNN
F 3 "~" V 4500 2900 50  0001 C CNN
	1    4500 2900
	0    -1   -1   0   
$EndComp
$Comp
L Device:D_Small_ALT D?
U 1 1 5E269A7C
P 4650 2900
F 0 "D?" V 4700 2900 50  0000 R CNN
F 1 "D_Small_ALT" V 4600 2900 50  0000 R CNN
F 2 "" V 4650 2900 50  0001 C CNN
F 3 "~" V 4650 2900 50  0001 C CNN
	1    4650 2900
	0    -1   -1   0   
$EndComp
Wire Wire Line
	4400 3100 4650 3100
Wire Wire Line
	4650 3250 4650 3100
Wire Wire Line
	4650 3100 4650 3000
Connection ~ 4650 3100
Wire Wire Line
	4500 3000 4500 3200
Connection ~ 4500 3200
Wire Wire Line
	4650 2800 4650 2700
Wire Wire Line
	4650 2700 4500 2700
Wire Wire Line
	4500 2700 4500 2800
Wire Wire Line
	3800 2700 3800 2900
Wire Wire Line
	4000 2900 4000 2700
Connection ~ 4000 2700
Wire Wire Line
	4000 2700 3800 2700
Wire Wire Line
	4000 2700 4500 2700
Connection ~ 4500 2700
$Comp
L power:+12V #PWR?
U 1 1 5E276D21
P 4000 2550
F 0 "#PWR?" H 4000 2400 50  0001 C CNN
F 1 "+12V" H 4015 2723 50  0000 C CNN
F 2 "" H 4000 2550 50  0001 C CNN
F 3 "" H 4000 2550 50  0001 C CNN
	1    4000 2550
	1    0    0    -1  
$EndComp
Wire Wire Line
	4000 2550 4000 2700
Wire Wire Line
	3400 3700 3250 3700
Wire Wire Line
	3250 3700 3250 3500
Wire Wire Line
	3250 3500 3400 3500
Wire Wire Line
	3250 3500 3250 2700
Wire Wire Line
	3250 2700 3800 2700
Connection ~ 3250 3500
Connection ~ 3800 2700
$Comp
L 74xx:74LS04 U?
U 1 1 5E27D55C
P 2900 3800
F 0 "U?" H 3000 3650 50  0000 C CNN
F 1 "74LS04" H 3050 3550 50  0000 C CNN
F 2 "" H 2900 3800 50  0001 C CNN
F 3 "http://www.ti.com/lit/gpn/sn74LS04" H 2900 3800 50  0001 C CNN
	1    2900 3800
	1    0    0    -1  
$EndComp
Wire Wire Line
	3400 3800 3200 3800
Wire Wire Line
	3400 3600 2500 3600
Wire Wire Line
	2500 3600 2500 3800
Wire Wire Line
	2500 3800 2600 3800
Text GLabel 2350 3800 0    50   Input ~ 0
DIRECTION
Wire Wire Line
	2500 3800 2350 3800
Connection ~ 2500 3800
Text GLabel 2350 3100 0    50   Input ~ 0
PWM_IN
Wire Wire Line
	3400 3100 2350 3100
$Comp
L Device:R_Small_US R?
U 1 1 5E28BFBF
P 3300 4550
F 0 "R?" H 3300 4650 50  0000 L CNN
F 1 "R_Small_US" H 3300 4450 50  0000 L CNN
F 2 "" H 3300 4550 50  0001 C CNN
F 3 "~" H 3300 4550 50  0001 C CNN
	1    3300 4550
	1    0    0    -1  
$EndComp
Wire Wire Line
	3300 4650 3300 4750
$Comp
L Device:R_Small_US R?
U 1 1 5E2954AB
P 3150 4550
F 0 "R?" H 3050 4650 50  0000 L CNN
F 1 "R_Small_US" H 2700 4450 50  0000 L CNN
F 2 "" H 3150 4550 50  0001 C CNN
F 3 "~" H 3150 4550 50  0001 C CNN
	1    3150 4550
	1    0    0    -1  
$EndComp
Wire Wire Line
	3150 4650 3150 4750
Wire Wire Line
	3400 4200 3150 4200
Wire Wire Line
	3150 4200 3150 4450
Wire Wire Line
	3300 4450 3300 4300
Wire Wire Line
	3300 4300 3400 4300
$Comp
L power:GND #PWR?
U 1 1 5E29D427
P 3150 4750
F 0 "#PWR?" H 3150 4500 50  0001 C CNN
F 1 "GND" H 3155 4577 50  0001 C CNN
F 2 "" H 3150 4750 50  0001 C CNN
F 3 "" H 3150 4750 50  0001 C CNN
	1    3150 4750
	1    0    0    -1  
$EndComp
$Comp
L power:GND #PWR?
U 1 1 5E29FD31
P 3300 4750
F 0 "#PWR?" H 3300 4500 50  0001 C CNN
F 1 "GND" H 3305 4577 50  0001 C CNN
F 2 "" H 3300 4750 50  0001 C CNN
F 3 "" H 3300 4750 50  0001 C CNN
	1    3300 4750
	1    0    0    -1  
$EndComp
Wire Wire Line
	4750 5400 4750 5100
Wire Wire Line
	4750 5100 6300 5100
Wire Wire Line
	4850 5300 4850 5600
Wire Wire Line
	4850 5600 4650 5600
Wire Wire Line
	4850 5300 5450 5300
$Comp
L Device:R_Small_US R?
U 1 1 5E2ACF13
P 4000 5150
F 0 "R?" V 3950 4950 50  0000 L CNN
F 1 "R_Small_US" V 3950 5250 50  0000 L CNN
F 2 "" H 4000 5150 50  0001 C CNN
F 3 "~" H 4000 5150 50  0001 C CNN
	1    4000 5150
	0    1    1    0   
$EndComp
Wire Wire Line
	4650 5400 4750 5400
Wire Wire Line
	4100 5150 4350 5150
Wire Wire Line
	4350 5150 4350 5400
Connection ~ 4350 5400
Wire Wire Line
	4350 5400 4250 5400
Wire Wire Line
	3550 5500 3550 5150
Wire Wire Line
	3550 5150 3900 5150
Wire Wire Line
	3550 5500 3650 5500
$Comp
L Device:R_Small_US R?
U 1 1 5E2BCBED
P 4350 5800
F 0 "R?" H 4418 5846 50  0000 L CNN
F 1 "R_Small_US" H 4418 5755 50  0000 L CNN
F 2 "" H 4350 5800 50  0001 C CNN
F 3 "~" H 4350 5800 50  0001 C CNN
	1    4350 5800
	1    0    0    -1  
$EndComp
Wire Wire Line
	4350 5700 4350 5600
Connection ~ 4350 5600
Wire Wire Line
	4350 5600 4250 5600
$Comp
L power:+6V #PWR?
U 1 1 5E2C3F46
P 4200 6050
F 0 "#PWR?" H 4200 5900 50  0001 C CNN
F 1 "+6V" V 4215 6178 50  0000 L CNN
F 2 "" H 4200 6050 50  0001 C CNN
F 3 "" H 4200 6050 50  0001 C CNN
	1    4200 6050
	0    -1   -1   0   
$EndComp
Wire Wire Line
	4350 5900 4350 6050
Wire Wire Line
	4350 6050 4200 6050
$Comp
L power:+24V #PWR?
U 1 1 5E2C9921
P 5900 2950
F 0 "#PWR?" H 5900 2800 50  0001 C CNN
F 1 "+24V" H 5915 3123 50  0000 C CNN
F 2 "" H 5900 2950 50  0001 C CNN
F 3 "" H 5900 2950 50  0001 C CNN
	1    5900 2950
	1    0    0    -1  
$EndComp
Wire Wire Line
	5900 2950 5900 3200
Connection ~ 5900 3200
Wire Wire Line
	5900 3200 5450 3200
Text GLabel 3300 5500 0    50   Input ~ 0
Current_Sensing
Wire Wire Line
	3550 5500 3300 5500
Connection ~ 3550 5500
Wire Wire Line
	6300 4000 7100 4000
Connection ~ 6300 4000
Wire Wire Line
	5450 3900 7100 3900
Connection ~ 5450 3900
Wire Wire Line
	5450 3900 5450 4000
Text GLabel 7100 3900 2    50   Input ~ 0
MOTOR+
Text GLabel 7100 4000 2    50   Input ~ 0
MOTOR-
Wire Wire Line
	4850 4600 6300 4600
Wire Wire Line
	5450 5300 5450 4500
Connection ~ 5450 5300
Connection ~ 5450 4500
Wire Wire Line
	4750 4700 6600 4700
Wire Wire Line
	6300 5100 6300 4600
Connection ~ 6300 5100
Connection ~ 6300 4600
$Comp
L Transistor_FET:BSC037N08NS5 Q?
U 1 1 5E43E535
P 8450 5050
F 0 "Q?" H 8300 5000 50  0000 L CNN
F 1 "BSC010N04LS" H 7800 4900 50  0000 L CNN
F 2 "Package_TO_SOT_SMD:TDSON-8-1" H 8650 4975 50  0001 L CIN
F 3 "http://www.infineon.com/dgdl/Infineon-BSC037N08NS5-DS-v02_00-EN.pdf?fileId=5546d4624ad04ef9014ae9ad3b8e1c33" V 8450 5050 50  0001 L CNN
	1    8450 5050
	-1   0    0    -1  
$EndComp
$Comp
L Driver_FET:LM5109ASD U?
U 1 1 5E443253
P 8700 3600
F 0 "U?" H 8700 4167 50  0000 C CNN
F 1 "LM5109ASD" H 8700 4076 50  0000 C CNN
F 2 "Package_SON:WSON-8_4x4mm_P0.8mm" H 8700 3000 50  0001 C CIN
F 3 "http://www.ti.com/lit/ds/symlink/lm5109a.pdf" H 8700 3600 50  0001 C CNN
	1    8700 3600
	1    0    0    -1  
$EndComp
$EndSCHEMATC
