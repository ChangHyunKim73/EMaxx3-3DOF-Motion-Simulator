EESchema Schematic File Version 4
LIBS:KeyPad-cache
EELAYER 30 0
EELAYER END
$Descr A4 11693 8268
encoding utf-8
Sheet 1 1
Title "Key Pad Board Schematic"
Date ""
Rev "1.0.0"
Comp "MAEUL SOFT Inc."
Comment1 ""
Comment2 ""
Comment3 ""
Comment4 ""
$EndDescr
$Comp
L Device:C_Small C13
U 1 1 5DC5E861
P 3200 -800
F 0 "C13" H 3100 -700 50  0000 L CNN
F 1 "22uF" H 3050 -900 50  0000 L CNN
F 2 "" H 3200 -800 50  0001 C CNN
F 3 "~" H 3200 -800 50  0001 C CNN
	1    3200 -800
	1    0    0    -1  
$EndComp
$Comp
L power:GND #PWR021
U 1 1 5DC6787D
P 3200 -600
F 0 "#PWR021" H 3200 -850 50  0001 C CNN
F 1 "GND" H 3205 -773 50  0001 C CNN
F 2 "" H 3200 -600 50  0001 C CNN
F 3 "" H 3200 -600 50  0001 C CNN
	1    3200 -600
	1    0    0    -1  
$EndComp
Text GLabel 2850 -1050 0    50   Input ~ 0
MCU_PS_IN_DUT
Wire Wire Line
	3000 -1050 2850 -1050
Wire Wire Line
	3200 -1050 3200 -900
$Comp
L power:+5V #PWR025
U 1 1 5D966603
P 3600 -1050
F 0 "#PWR025" H 3600 -1200 50  0001 C CNN
F 1 "+5V" V 3615 -922 50  0000 L CNN
F 2 "" H 3600 -1050 50  0001 C CNN
F 3 "" H 3600 -1050 50  0001 C CNN
	1    3600 -1050
	0    1    1    0   
$EndComp
$Comp
L Device:D_TVS_ALT TVS1
U 1 1 5D79418C
P 3000 -850
F 0 "TVS1" V 2950 -1100 50  0000 L CNN
F 1 "SMAJ12CA" V 3100 -1300 50  0000 L CNN
F 2 "" H 3000 -850 50  0001 C CNN
F 3 "~" H 3000 -850 50  0001 C CNN
	1    3000 -850
	0    1    1    0   
$EndComp
$Comp
L power:GND #PWR018
U 1 1 5D7FCF93
P 3000 -600
F 0 "#PWR018" H 3000 -850 50  0001 C CNN
F 1 "GND" H 3005 -773 50  0001 C CNN
F 2 "" H 3000 -600 50  0001 C CNN
F 3 "" H 3000 -600 50  0001 C CNN
	1    3000 -600
	1    0    0    -1  
$EndComp
Wire Wire Line
	3000 -1000 3000 -1050
Connection ~ 3000 -1050
$Comp
L Device:R_Small_US R27
U 1 1 5E7B757B
P 5250 2450
F 0 "R27" V 5450 2400 50  0000 L CNN
F 1 "330" V 5350 2400 50  0000 L CNN
F 2 "" H 5250 2450 50  0001 C CNN
F 3 "~" H 5250 2450 50  0001 C CNN
	1    5250 2450
	0    1    -1   0   
$EndComp
Wire Wire Line
	3000 -1050 3200 -1050
Connection ~ 3200 -1050
$Comp
L Device:R_Small_US R11
U 1 1 623C7999
P 3400 -900
F 0 "R11" H 3450 -900 50  0000 L CNN
F 1 "1K" H 3450 -950 50  0000 L CNN
F 2 "" H 3400 -900 50  0001 C CNN
F 3 "~" H 3400 -900 50  0001 C CNN
	1    3400 -900
	1    0    0    -1  
$EndComp
$Comp
L Device:LED_Small_ALT D3
U 1 1 623C799F
P 3400 -700
F 0 "D3" V 3450 -750 50  0000 R CNN
F 1 "Red (Power In)" V 3400 -750 50  0000 R CNN
F 2 "" V 3400 -700 50  0001 C CNN
F 3 "~" V 3400 -700 50  0001 C CNN
	1    3400 -700
	0    -1   -1   0   
$EndComp
$Comp
L power:GND #PWR024
U 1 1 6244D4CE
P 3400 -600
F 0 "#PWR024" H 3400 -850 50  0001 C CNN
F 1 "GND" H 3405 -773 50  0001 C CNN
F 2 "" H 3400 -600 50  0001 C CNN
F 3 "" H 3400 -600 50  0001 C CNN
	1    3400 -600
	1    0    0    -1  
$EndComp
Wire Wire Line
	3200 -600 3200 -700
Wire Wire Line
	3000 -700 3000 -600
Wire Wire Line
	3200 -1050 3400 -1050
Wire Wire Line
	3400 -1000 3400 -1050
Connection ~ 3400 -1050
Wire Wire Line
	3400 -1050 3600 -1050
Connection ~ 3600 -1050
Wire Wire Line
	3600 -1050 3650 -1050
$Comp
L Switch:SW_Push SW1
U 1 1 5DDF1FA2
P 4100 -250
F 0 "SW1" H 4300 -100 50  0000 C CNN
F 1 "TS42 (RESET)" H 4500 -200 50  0000 C CNN
F 2 "" H 4100 -50 50  0001 C CNN
F 3 "~" H 4100 -50 50  0001 C CNN
	1    4100 -250
	1    0    0    -1  
$EndComp
$Comp
L Switch:SW_DIP_x01 SW?
U 1 1 5E4FF899
P 3000 2750
F 0 "SW?" H 3000 3017 50  0000 C CNN
F 1 "ITS-1103T" H 3000 2926 50  0000 C CNN
F 2 "" H 3000 2750 50  0001 C CNN
F 3 "~" H 3000 2750 50  0001 C CNN
	1    3000 2750
	1    0    0    -1  
$EndComp
Text GLabel 3500 2750 2    50   Input ~ 0
EX_DI0
Wire Wire Line
	3500 2750 3300 2750
$Comp
L Switch:SW_DIP_x01 SW?
U 1 1 5E4A4866
P 3000 3200
F 0 "SW?" H 3000 3467 50  0000 C CNN
F 1 "ITS-1103T" H 3000 3376 50  0000 C CNN
F 2 "" H 3000 3200 50  0001 C CNN
F 3 "~" H 3000 3200 50  0001 C CNN
	1    3000 3200
	1    0    0    -1  
$EndComp
Text GLabel 3500 3200 2    50   Input ~ 0
EX_DI1
Wire Wire Line
	3500 3200 3300 3200
$Comp
L Switch:SW_DIP_x01 SW?
U 1 1 5E4A4D1E
P 3000 3650
F 0 "SW?" H 3000 3917 50  0000 C CNN
F 1 "ITS-1103T" H 3000 3826 50  0000 C CNN
F 2 "" H 3000 3650 50  0001 C CNN
F 3 "~" H 3000 3650 50  0001 C CNN
	1    3000 3650
	1    0    0    -1  
$EndComp
Text GLabel 3500 3650 2    50   Input ~ 0
EX_DI2
Wire Wire Line
	3500 3650 3300 3650
$Comp
L Switch:SW_DIP_x01 SW?
U 1 1 5E4A533B
P 3000 4100
F 0 "SW?" H 3000 4367 50  0000 C CNN
F 1 "ITS-1103T" H 3000 4276 50  0000 C CNN
F 2 "" H 3000 4100 50  0001 C CNN
F 3 "~" H 3000 4100 50  0001 C CNN
	1    3000 4100
	1    0    0    -1  
$EndComp
Text GLabel 3500 4100 2    50   Input ~ 0
EX_DI3
Wire Wire Line
	3500 4100 3300 4100
$Comp
L Switch:SW_DIP_x01 SW?
U 1 1 5E4A5677
P 3000 4550
F 0 "SW?" H 3000 4817 50  0000 C CNN
F 1 "ITS-1103T" H 3000 4726 50  0000 C CNN
F 2 "" H 3000 4550 50  0001 C CNN
F 3 "~" H 3000 4550 50  0001 C CNN
	1    3000 4550
	1    0    0    -1  
$EndComp
Text GLabel 3500 4550 2    50   Input ~ 0
EX_DI4
Wire Wire Line
	3500 4550 3300 4550
$Comp
L Switch:SW_DIP_x01 SW?
U 1 1 5E4A5C3F
P 3000 5000
F 0 "SW?" H 3000 5267 50  0000 C CNN
F 1 "ITS-1103T" H 3000 5176 50  0000 C CNN
F 2 "" H 3000 5000 50  0001 C CNN
F 3 "~" H 3000 5000 50  0001 C CNN
	1    3000 5000
	1    0    0    -1  
$EndComp
Text GLabel 3500 5000 2    50   Input ~ 0
EX_DI5
Wire Wire Line
	3500 5000 3300 5000
$Comp
L Switch:SW_DIP_x01 SW?
U 1 1 5E4A60F3
P 3000 5450
F 0 "SW?" H 3000 5717 50  0000 C CNN
F 1 "ITS-1103T" H 3000 5626 50  0000 C CNN
F 2 "" H 3000 5450 50  0001 C CNN
F 3 "~" H 3000 5450 50  0001 C CNN
	1    3000 5450
	1    0    0    -1  
$EndComp
Text GLabel 3500 5450 2    50   Input ~ 0
EX_DI6
Wire Wire Line
	3500 5450 3300 5450
$Comp
L Device:Buzzer BZ?
U 1 1 5E4A63F0
P 3000 2200
F 0 "BZ?" H 3152 2229 50  0000 L CNN
F 1 "BTM-0327" H 3152 2138 50  0000 L CNN
F 2 "" V 2975 2300 50  0001 C CNN
F 3 "~" V 2975 2300 50  0001 C CNN
	1    3000 2200
	1    0    0    -1  
$EndComp
Text GLabel 3500 1900 2    50   Input ~ 0
D3
Wire Wire Line
	2850 1900 2850 2100
Wire Wire Line
	2850 2100 2900 2100
Wire Wire Line
	2850 1900 3500 1900
Wire Wire Line
	2900 2300 2700 2300
Wire Wire Line
	2700 2300 2700 2750
Wire Wire Line
	2700 2750 2700 3200
Connection ~ 2700 2750
Wire Wire Line
	2700 3200 2700 3650
Connection ~ 2700 3200
Wire Wire Line
	2700 3650 2700 4100
Connection ~ 2700 3650
Wire Wire Line
	2700 4100 2700 4550
Connection ~ 2700 4100
Wire Wire Line
	2700 4550 2700 5000
Connection ~ 2700 4550
Wire Wire Line
	2700 5000 2700 5450
Connection ~ 2700 5000
$Comp
L power:GNDREF #PWR?
U 1 1 5E4A9F66
P 2700 5700
F 0 "#PWR?" H 2700 5450 50  0001 C CNN
F 1 "GNDREF" H 2705 5527 50  0001 C CNN
F 2 "" H 2700 5700 50  0001 C CNN
F 3 "" H 2700 5700 50  0001 C CNN
	1    2700 5700
	1    0    0    -1  
$EndComp
Wire Wire Line
	2700 5700 2700 5450
Connection ~ 2700 5450
$Comp
L Device:LED_Small_ALT D?
U 1 1 5E4AC7D6
P 4950 2450
F 0 "D?" H 5000 2650 50  0000 R CNN
F 1 "RED 3mm" H 5100 2550 50  0000 R CNN
F 2 "" V 4950 2450 50  0001 C CNN
F 3 "~" V 4950 2450 50  0001 C CNN
	1    4950 2450
	1    0    0    -1  
$EndComp
Text GLabel 5550 2450 2    50   Input ~ 0
EX_DO0
Wire Wire Line
	5550 2450 5350 2450
Wire Wire Line
	5150 2450 5050 2450
Wire Wire Line
	4850 2450 4700 2450
$Comp
L Device:R_Small_US R?
U 1 1 5E4AFBF2
P 5250 2800
F 0 "R?" V 5450 2750 50  0000 L CNN
F 1 "330" V 5350 2750 50  0000 L CNN
F 2 "" H 5250 2800 50  0001 C CNN
F 3 "~" H 5250 2800 50  0001 C CNN
	1    5250 2800
	0    1    -1   0   
$EndComp
$Comp
L Device:LED_Small_ALT D?
U 1 1 5E4AFBF8
P 4950 2800
F 0 "D?" H 4950 3000 50  0000 R CNN
F 1 "ORANGE 3mm" H 5150 2900 50  0000 R CNN
F 2 "" V 4950 2800 50  0001 C CNN
F 3 "~" V 4950 2800 50  0001 C CNN
	1    4950 2800
	1    0    0    -1  
$EndComp
Text GLabel 5550 2800 2    50   Input ~ 0
EX_DO1
Wire Wire Line
	5550 2800 5350 2800
Wire Wire Line
	5150 2800 5050 2800
Wire Wire Line
	4850 2800 4700 2800
$Comp
L Device:R_Small_US R?
U 1 1 5E4B08CB
P 5250 3150
F 0 "R?" V 5450 3100 50  0000 L CNN
F 1 "330" V 5350 3100 50  0000 L CNN
F 2 "" H 5250 3150 50  0001 C CNN
F 3 "~" H 5250 3150 50  0001 C CNN
	1    5250 3150
	0    1    -1   0   
$EndComp
$Comp
L Device:LED_Small_ALT D?
U 1 1 5E4B08D1
P 4950 3150
F 0 "D?" H 4950 3300 50  0000 R CNN
F 1 "YELLOW 3mm" H 5150 3250 50  0000 R CNN
F 2 "" V 4950 3150 50  0001 C CNN
F 3 "~" V 4950 3150 50  0001 C CNN
	1    4950 3150
	1    0    0    -1  
$EndComp
Text GLabel 5550 3150 2    50   Input ~ 0
EX_DO2
Wire Wire Line
	5550 3150 5350 3150
Wire Wire Line
	5150 3150 5050 3150
Wire Wire Line
	4850 3150 4700 3150
$Comp
L Device:R_Small_US R?
U 1 1 5E4B16A2
P 5250 3500
F 0 "R?" V 5450 3450 50  0000 L CNN
F 1 "330" V 5350 3450 50  0000 L CNN
F 2 "" H 5250 3500 50  0001 C CNN
F 3 "~" H 5250 3500 50  0001 C CNN
	1    5250 3500
	0    1    -1   0   
$EndComp
$Comp
L Device:LED_Small_ALT D?
U 1 1 5E4B16A8
P 4950 3500
F 0 "D?" H 4950 3650 50  0000 R CNN
F 1 "RED 3mm" H 5100 3600 50  0000 R CNN
F 2 "" V 4950 3500 50  0001 C CNN
F 3 "~" V 4950 3500 50  0001 C CNN
	1    4950 3500
	1    0    0    -1  
$EndComp
Wire Wire Line
	5550 3500 5350 3500
Wire Wire Line
	5150 3500 5050 3500
Wire Wire Line
	4850 3500 4700 3500
Wire Wire Line
	4700 2450 4700 2800
Wire Wire Line
	4700 2800 4700 3150
Connection ~ 4700 2800
Wire Wire Line
	4700 3150 4700 3500
Connection ~ 4700 3150
$Comp
L power:GNDREF #PWR?
U 1 1 5E4B5C54
P 4700 3750
F 0 "#PWR?" H 4700 3500 50  0001 C CNN
F 1 "GNDREF" H 4705 3577 50  0001 C CNN
F 2 "" H 4700 3750 50  0001 C CNN
F 3 "" H 4700 3750 50  0001 C CNN
	1    4700 3750
	1    0    0    -1  
$EndComp
Wire Wire Line
	4700 3500 4700 3750
Connection ~ 4700 3500
$Comp
L power:+5V #PWR?
U 1 1 5E4B77F3
P 5550 3500
F 0 "#PWR?" H 5550 3350 50  0001 C CNN
F 1 "+5V" V 5565 3628 50  0000 L CNN
F 2 "" H 5550 3500 50  0001 C CNN
F 3 "" H 5550 3500 50  0001 C CNN
	1    5550 3500
	0    1    1    0   
$EndComp
Text Notes 4750 2550 0    50   ~ 0
AUTO_LAMP
Text Notes 4750 2900 0    50   ~ 0
RUN_LAMP
Text Notes 4750 3250 0    50   ~ 0
ERROR_LAMP
Text Notes 4750 3650 0    50   ~ 0
POWER_LAMP
$Comp
L Connector_Generic:Conn_02x08_Odd_Even J?
U 1 1 5E4BB8CF
P 7700 2800
F 0 "J?" H 7750 3317 50  0000 C CNN
F 1 "KEYPAD" H 7750 3226 50  0000 C CNN
F 2 "" H 7700 2800 50  0001 C CNN
F 3 "~" H 7700 2800 50  0001 C CNN
	1    7700 2800
	1    0    0    -1  
$EndComp
Text GLabel 7350 2500 0    50   Input ~ 0
D3
Text GLabel 7350 2600 0    50   Input ~ 0
EX_DI1
Text GLabel 7350 2700 0    50   Input ~ 0
EX_DI3
Text GLabel 7350 2800 0    50   Input ~ 0
EX_DI5
Text GLabel 7350 2900 0    50   Input ~ 0
EX_DO0
Text GLabel 7350 3000 0    50   Input ~ 0
EX_DO2
Text GLabel 8150 2500 2    50   Input ~ 0
EX_DI0
Text GLabel 8150 2600 2    50   Input ~ 0
EX_DI2
Text GLabel 8150 2700 2    50   Input ~ 0
EX_DI4
Text GLabel 8150 2800 2    50   Input ~ 0
EX_DI6
Text GLabel 8150 2900 2    50   Input ~ 0
EX_DO1
$Comp
L power:+5V #PWR?
U 1 1 5E4C4684
P 7300 3200
F 0 "#PWR?" H 7300 3050 50  0001 C CNN
F 1 "+5V" V 7315 3328 50  0000 L CNN
F 2 "" H 7300 3200 50  0001 C CNN
F 3 "" H 7300 3200 50  0001 C CNN
	1    7300 3200
	0    -1   -1   0   
$EndComp
Wire Wire Line
	7500 3100 7500 3200
Wire Wire Line
	7300 3200 7500 3200
Connection ~ 7500 3200
$Comp
L power:GNDREF #PWR?
U 1 1 5E4C7895
P 8150 3250
F 0 "#PWR?" H 8150 3000 50  0001 C CNN
F 1 "GNDREF" H 8155 3077 50  0001 C CNN
F 2 "" H 8150 3250 50  0001 C CNN
F 3 "" H 8150 3250 50  0001 C CNN
	1    8150 3250
	1    0    0    -1  
$EndComp
Wire Wire Line
	8150 3250 8150 3100
Wire Wire Line
	8150 3100 8000 3100
Wire Wire Line
	8000 3200 8000 3100
Connection ~ 8000 3100
Wire Wire Line
	7500 2500 7350 2500
Wire Wire Line
	7350 2600 7500 2600
Wire Wire Line
	7500 2700 7350 2700
Wire Wire Line
	7350 2800 7500 2800
Wire Wire Line
	7500 2900 7350 2900
Wire Wire Line
	7350 3000 7500 3000
Wire Wire Line
	8000 2900 8150 2900
Wire Wire Line
	8150 2800 8000 2800
Wire Wire Line
	8000 2700 8150 2700
Wire Wire Line
	8150 2600 8000 2600
Wire Wire Line
	8000 2500 8150 2500
Text Notes 3250 2900 0    50   ~ 0
MODE
Text Notes 3250 3350 0    50   ~ 0
START
Text Notes 3250 3800 0    50   ~ 0
STOP
Text Notes 3250 4250 0    50   ~ 0
JOG UP
Text Notes 3250 4700 0    50   ~ 0
JOG DOWN
Text Notes 3250 5150 0    50   ~ 0
ENTER
Text Notes 3250 5600 0    50   ~ 0
ESC
$EndSCHEMATC
