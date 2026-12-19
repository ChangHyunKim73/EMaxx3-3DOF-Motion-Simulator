EESchema Schematic File Version 4
LIBS:servo_controller_1.2-cache
EELAYER 30 0
EELAYER END
$Descr A4 11693 8268
encoding utf-8
Sheet 1 1
Title "DC Motor Drive Schematic"
Date ""
Rev "1.0.0"
Comp "MAEUL SOFT Inc."
Comment1 ""
Comment2 ""
Comment3 ""
Comment4 ""
$EndDescr
Wire Wire Line
	3150 6100 3250 6100
Text Label 3150 6100 0    10   ~ 0
GND
Wire Wire Line
	4750 1300 4950 1300
Text Label 4750 1300 0    10   ~ 0
GND
Wire Wire Line
	1750 3800 1450 3800
Wire Wire Line
	1450 3800 1150 3800
Wire Wire Line
	850  3800 1150 3800
Wire Wire Line
	1450 4000 1450 4400
Wire Wire Line
	2050 5300 2050 5200
Wire Wire Line
	2050 5100 2050 5200
Wire Wire Line
	1150 5100 1450 5100
Wire Wire Line
	1450 5100 2050 5100
Wire Wire Line
	1450 4400 1450 5100
Wire Wire Line
	1150 3800 1150 5100
Connection ~ 1450 3800
Connection ~ 1150 3800
Connection ~ 2050 5100
Connection ~ 1450 4400
Connection ~ 1450 5100
Connection ~ 2050 5200
Text Label 1750 3800 0    10   ~ 0
GND
Wire Wire Line
	2350 2500 2350 1800
Wire Wire Line
	2350 1800 2250 1800
Wire Wire Line
	2350 2500 2650 2500
Wire Wire Line
	2650 2500 3150 2500
Connection ~ 2650 2500
Connection ~ 2350 2500
Text Label 2350 2500 0    10   ~ 0
GND
Wire Wire Line
	4750 4000 4750 3900
Wire Wire Line
	5050 3900 5050 4000
Wire Wire Line
	5050 4000 4750 4000
Connection ~ 4750 4000
Text Label 4750 4000 0    10   ~ 0
GND
Wire Wire Line
	8850 5000 8850 4900
Wire Wire Line
	8250 4800 8550 4800
Wire Wire Line
	8550 4800 8550 4900
Wire Wire Line
	8550 4900 8850 4900
Connection ~ 8850 4900
Text Label 8850 5000 0    10   ~ 0
GND
Wire Wire Line
	9550 5000 9850 5000
Wire Wire Line
	9850 5000 10350 5000
Wire Wire Line
	10350 5000 10350 4800
Connection ~ 9850 5000
Connection ~ 10350 5000
Text Label 9550 5000 0    10   ~ 0
GND
Wire Wire Line
	7550 5300 7550 5500
Text Label 7550 5300 0    10   ~ 0
GND
Wire Wire Line
	6550 5500 6550 5400
Text Label 6550 5500 0    10   ~ 0
GND
Wire Wire Line
	5450 3100 5450 3000
Wire Wire Line
	5650 3700 5650 4000
Wire Wire Line
	5650 3700 5650 3000
Wire Wire Line
	5650 3000 7150 3000
Wire Wire Line
	7150 3000 8050 3000
Wire Wire Line
	5450 3000 5650 3000
Wire Wire Line
	7150 3700 7150 3400
Wire Wire Line
	7150 3400 7150 3000
Connection ~ 5650 3700
Connection ~ 5650 3000
Connection ~ 7150 3400
Connection ~ 7150 3000
Text Label 5450 3100 0    10   ~ 0
GND
Wire Wire Line
	2050 4100 2050 4000
Wire Wire Line
	2050 4000 1850 4000
Wire Wire Line
	1850 4000 1750 4000
Connection ~ 1850 4000
Wire Wire Line
	2050 4300 2050 4400
Wire Wire Line
	2050 4400 1850 4400
Wire Wire Line
	1850 4400 1750 4400
Connection ~ 1850 4400
Wire Wire Line
	2050 3100 1850 3100
Text Label 1850 3100 0    70   ~ 0
RESET
Wire Wire Line
	2550 6100 2450 6100
Text Label 2450 6100 0    70   ~ 0
RESET
Wire Wire Line
	3950 5400 4150 5400
Text Label 4050 5400 0    70   ~ 0
SCK
Wire Wire Line
	2550 6000 2450 6000
Text Label 2450 6000 0    70   ~ 0
SCK
Wire Wire Line
	3950 5300 4150 5300
Text Label 4050 5300 0    70   ~ 0
MISO
Wire Wire Line
	2550 5900 2450 5900
Text Label 2450 5900 0    70   ~ 0
MISO
Wire Wire Line
	3950 5200 4150 5200
Text Label 4050 5200 0    70   ~ 0
MOSI
Wire Wire Line
	3150 6000 3250 6000
Text Label 3250 6000 0    70   ~ 0
MOSI
Wire Wire Line
	3950 4200 4150 4200
Text Label 4050 4200 0    70   ~ 0
A
Wire Wire Line
	5550 1300 5650 1300
Text Label 5650 1300 0    70   ~ 0
A
Wire Wire Line
	3950 4300 4150 4300
Text Label 4050 4300 0    70   ~ 0
B
Wire Wire Line
	5550 1600 5650 1600
Text Label 5650 1600 0    70   ~ 0
B
Wire Wire Line
	3950 4500 4150 4500
Text Label 4050 4500 0    70   ~ 0
DIR
Wire Wire Line
	3050 1300 3150 1300
Text Label 3150 1300 0    70   ~ 0
DIR
Wire Wire Line
	2050 3700 2050 3500
Wire Wire Line
	2050 3500 2050 3400
Wire Wire Line
	1150 3300 1150 3500
Wire Wire Line
	850  3500 850  3300
Wire Wire Line
	850  3300 1150 3300
Wire Wire Line
	1150 3300 1450 3300
Wire Wire Line
	1450 3300 1750 3300
Wire Wire Line
	1750 3300 2050 3300
Wire Wire Line
	1450 3500 1450 3300
Wire Wire Line
	1750 3500 1750 3300
Wire Wire Line
	2050 3400 2050 3300
Wire Wire Line
	5050 3100 5050 2800
Wire Wire Line
	5050 2800 1450 2800
Wire Wire Line
	1450 2800 1450 3300
Connection ~ 2050 3500
Connection ~ 2050 3400
Connection ~ 2050 3300
Connection ~ 1750 3300
Connection ~ 1450 3300
Connection ~ 1150 3300
Text Label 850  3300 0    70   ~ 0
5V
Wire Wire Line
	3150 5900 3250 5900
Text Label 3250 5900 0    70   ~ 0
5V
Wire Wire Line
	4750 1600 4950 1600
Text Label 4850 1600 0    70   ~ 0
5V
Wire Wire Line
	2250 1300 2450 1300
Wire Wire Line
	2450 1300 2450 1200
Wire Wire Line
	2450 1200 3550 1200
Wire Wire Line
	3550 1200 3550 1500
Text Label 2350 1300 0    70   ~ 0
5V
Wire Wire Line
	6950 5300 6950 5600
Text Label 6950 5600 1    70   ~ 0
5V
Wire Wire Line
	4750 3600 4750 3400
Wire Wire Line
	9250 3900 9650 3900
Wire Wire Line
	8250 4200 8350 4200
Wire Wire Line
	8350 4200 8350 3900
Wire Wire Line
	8350 3900 9250 3900
Connection ~ 9250 3900
Wire Wire Line
	8250 5300 8250 5000
Wire Wire Line
	8250 5300 9050 5300
Wire Wire Line
	8250 4000 8250 3600
Wire Wire Line
	8250 3600 9050 3600
Wire Wire Line
	8250 4400 8450 4400
Wire Wire Line
	8450 4400 8450 4200
Wire Wire Line
	8450 4200 9050 4200
Wire Wire Line
	8250 4600 8550 4600
Wire Wire Line
	8550 4600 8550 4500
Wire Wire Line
	8550 4500 8850 4500
Wire Wire Line
	8850 4500 9250 4500
Wire Wire Line
	9250 5000 9250 4500
Connection ~ 8850 4500
Connection ~ 9250 4500
Wire Wire Line
	7950 5300 7950 5600
Wire Wire Line
	7950 5600 9250 5600
Wire Wire Line
	9250 5600 9550 5600
Wire Wire Line
	9650 4000 9550 4000
Wire Wire Line
	9550 4000 9550 4400
Wire Wire Line
	9550 4400 9350 4400
Wire Wire Line
	9350 4400 9350 5100
Wire Wire Line
	9350 5100 9550 5100
Wire Wire Line
	9550 5100 9550 5600
Connection ~ 9250 5600
Wire Wire Line
	7750 5300 7750 5900
Wire Wire Line
	7750 5900 9050 5900
Wire Wire Line
	7750 3700 7750 3500
Wire Wire Line
	7350 3700 7250 3700
Wire Wire Line
	7250 3700 7250 3500
Wire Wire Line
	7550 3700 7550 3500
Wire Wire Line
	6750 3400 6750 3700
Wire Wire Line
	6750 3700 6950 3700
Connection ~ 6750 3400
Wire Wire Line
	5950 3700 6250 3700
Wire Wire Line
	6250 3700 6350 3700
Wire Wire Line
	6350 3700 6650 3700
Wire Wire Line
	6650 3700 6650 4000
Wire Wire Line
	6350 3400 6350 3700
Wire Wire Line
	6250 3700 6250 4200
Wire Wire Line
	6250 4200 5850 4200
Wire Wire Line
	5850 4200 5850 5000
Wire Wire Line
	5850 5000 6050 5000
Connection ~ 6350 3700
Connection ~ 6250 3700
Wire Wire Line
	6550 5000 6650 5000
Wire Wire Line
	6450 5000 6550 5000
Connection ~ 6550 5000
Wire Wire Line
	5950 4000 6450 4000
Wire Wire Line
	6450 4000 6450 4200
Wire Wire Line
	6450 4200 6650 4200
Wire Wire Line
	7350 5300 7350 5600
Text Label 7350 5600 1    70   ~ 0
PH
Wire Wire Line
	3950 5000 4150 5000
Text Label 4050 5000 0    70   ~ 0
PH
Wire Wire Line
	6250 4400 6650 4400
Text Label 6250 4400 0    70   ~ 0
FAULT
Wire Wire Line
	3950 3300 4150 3300
Text Label 4050 3300 0    70   ~ 0
FAULT
Wire Wire Line
	9550 4700 9850 4700
Wire Wire Line
	9250 6200 10150 6200
Wire Wire Line
	10150 6200 10150 4700
Wire Wire Line
	9250 3300 10150 3300
Wire Wire Line
	10150 3300 10150 4700
Wire Wire Line
	9850 4700 10150 4700
Wire Wire Line
	7950 3700 8050 3700
Wire Wire Line
	8050 3700 8050 3500
Wire Wire Line
	8050 3500 8050 3300
Wire Wire Line
	9250 3300 8050 3300
Wire Wire Line
	10150 4700 10350 4700
Connection ~ 10150 4700
Connection ~ 8050 3500
Connection ~ 8050 3300
Connection ~ 9250 3300
Connection ~ 9850 4700
Wire Wire Line
	7150 5300 7150 5600
Text Label 7150 5600 1    70   ~ 0
EN
Wire Wire Line
	3950 5100 4150 5100
Text Label 4050 5100 0    70   ~ 0
EN
Wire Wire Line
	3950 4000 4150 4000
Text Label 4050 4000 0    70   ~ 0
RES
Wire Wire Line
	3050 1700 3150 1700
Text Label 3150 1700 0    70   ~ 0
RES
Wire Wire Line
	3950 4100 4150 4100
Text Label 4050 4100 0    70   ~ 0
ERR
Wire Wire Line
	3750 2100 3950 2100
Text Label 3850 2100 0    70   ~ 0
ERR
Wire Wire Line
	3950 4400 4150 4400
Text Label 4050 4400 0    70   ~ 0
STP
Wire Wire Line
	3050 1500 3150 1500
Text Label 3150 1500 0    70   ~ 0
STP
Wire Wire Line
	3950 3400 4350 3400
Wire Wire Line
	5050 3600 5050 3500
Wire Wire Line
	4750 1400 5050 1400
Wire Wire Line
	5050 1400 5050 1300
Wire Wire Line
	5050 1300 5150 1300
Wire Wire Line
	4750 1500 5050 1500
Wire Wire Line
	5050 1500 5050 1600
Wire Wire Line
	5050 1600 5150 1600
Wire Wire Line
	2250 1400 2550 1400
Wire Wire Line
	2550 1400 2550 1300
Wire Wire Line
	2550 1300 2650 1300
Wire Wire Line
	2250 1500 2650 1500
Wire Wire Line
	2250 1700 2450 1700
Wire Wire Line
	2450 1700 2450 1900
Wire Wire Line
	2450 1900 2650 1900
Wire Wire Line
	2650 1900 3550 1900
Connection ~ 2650 1900
Wire Wire Line
	2250 1600 2550 1600
Wire Wire Line
	2650 1700 2550 1700
Wire Wire Line
	2550 1700 2550 1600
Wire Wire Line
	6650 4800 6250 4800
Text Label 6250 4800 0    70   ~ 0
ISENSE
Wire Wire Line
	3950 3100 4150 3100
Text Label 4050 3100 0    70   ~ 0
ISENSE
Wire Wire Line
	3950 3200 4150 3200
Text Label 4050 3200 0    70   ~ 0
OVC
Wire Wire Line
	6650 4600 6250 4600
Text Label 6250 4600 0    70   ~ 0
OVC
Wire Wire Line
	2950 2300 2950 2100
Wire Wire Line
	2950 2100 3150 2100
Wire Wire Line
	3150 2100 3350 2100
Connection ~ 3150 2100
Wire Wire Line
	3950 4900 4150 4900
Wire Wire Line
	3950 4600 4150 4600
Wire Wire Line
	3950 4700 4150 4700
Wire Wire Line
	3950 3500 4150 3500
Wire Wire Line
	3950 3600 4150 3600
Wire Wire Line
	3950 3700 4150 3700
Wire Wire Line
	3950 3800 4150 3800
$Comp
L servo_controller_1.2-eagle-import:JST-PH6 CONTROL
U 1 1 E2EDA20F
P 1950 1500
F 0 "CONTROL" H 1850 1830 59  0000 L BNN
F 1 "JST-PH6" H 1850 1010 59  0000 L BNN
F 2 "servo_controller_1.2:JST-PH6" H 1950 1500 50  0001 C CNN
F 3 "" H 1950 1500 50  0001 C CNN
	1    1950 1500
	1    0    0    -1  
$EndComp
$Comp
L servo_controller_1.2-eagle-import:STAND-OFF STANDOFF1
U 1 1 8BDC6CF5
P 1550 1300
F 0 "STANDOFF1" H 1550 1300 50  0001 C CNN
F 1 "STAND-OFF" H 1550 1300 50  0001 C CNN
F 2 "servo_controller_1.2:STAND-OFF" H 1550 1300 50  0001 C CNN
F 3 "" H 1550 1300 50  0001 C CNN
	1    1550 1300
	1    0    0    -1  
$EndComp
$Comp
L servo_controller_1.2-eagle-import:STAND-OFF STANDOFF2
U 1 1 B412F2A4
P 1550 1900
F 0 "STANDOFF2" H 1550 1900 50  0001 C CNN
F 1 "STAND-OFF" H 1550 1900 50  0001 C CNN
F 2 "servo_controller_1.2:STAND-OFF" H 1550 1900 50  0001 C CNN
F 3 "" H 1550 1900 50  0001 C CNN
	1    1550 1900
	1    0    0    -1  
$EndComp
$Comp
L servo_controller_1.2-eagle-import:STAND-OFF STANDOFF3
U 1 1 AA2E56E5
P 1550 1500
F 0 "STANDOFF3" H 1550 1500 50  0001 C CNN
F 1 "STAND-OFF" H 1550 1500 50  0001 C CNN
F 2 "servo_controller_1.2:STAND-OFF" H 1550 1500 50  0001 C CNN
F 3 "" H 1550 1500 50  0001 C CNN
	1    1550 1500
	1    0    0    -1  
$EndComp
$Comp
L servo_controller_1.2-eagle-import:STAND-OFF STANDOFF4
U 1 1 76634FB5
P 1550 1700
F 0 "STANDOFF4" H 1550 1700 50  0001 C CNN
F 1 "STAND-OFF" H 1550 1700 50  0001 C CNN
F 2 "servo_controller_1.2:STAND-OFF" H 1550 1700 50  0001 C CNN
F 3 "" H 1550 1700 50  0001 C CNN
	1    1550 1700
	1    0    0    -1  
$EndComp
$Comp
L servo_controller_1.2-eagle-import:ATMEGA168 M328P
U 1 1 E33A8339
P 2950 4100
F 0 "M328P" H 2250 2600 59  0000 L BNN
F 1 "ATMEGA168" H 2250 5220 59  0000 L BNN
F 2 "servo_controller_1.2:TQFP32-08" H 2950 4100 50  0001 C CNN
F 3 "" H 2950 4100 50  0001 C CNN
	1    2950 4100
	1    0    0    -1  
$EndComp
$Comp
L servo_controller_1.2-eagle-import:JST-PH4 ENCODER
U 1 1 E6C2A2AB
P 4450 1400
F 0 "ENCODER" H 4350 1630 59  0000 L BNN
F 1 "JST-PH4" H 4350 1010 59  0000 L BNN
F 2 "servo_controller_1.2:JST-PH4" H 4450 1400 50  0001 C CNN
F 3 "" H 4450 1400 50  0001 C CNN
	1    4450 1400
	1    0    0    -1  
$EndComp
$Comp
L servo_controller_1.2-eagle-import:C-USC0603 C2
U 1 1 AEC71D01
P 1450 3600
F 0 "C2" H 1490 3625 59  0000 L BNN
F 1 "100n" H 1490 3435 59  0000 L BNN
F 2 "servo_controller_1.2:C0603" H 1450 3600 50  0001 C CNN
F 3 "" H 1450 3600 50  0001 C CNN
	1    1450 3600
	1    0    0    -1  
$EndComp
$Comp
L servo_controller_1.2-eagle-import:C-USC0603 C3
U 1 1 EE7D9419
P 1150 3600
F 0 "C3" H 1190 3625 59  0000 L BNN
F 1 "100n" H 1190 3435 59  0000 L BNN
F 2 "servo_controller_1.2:C0603" H 1150 3600 50  0001 C CNN
F 3 "" H 1150 3600 50  0001 C CNN
	1    1150 3600
	1    0    0    -1  
$EndComp
$Comp
L servo_controller_1.2-eagle-import:C-USC0603 C1
U 1 1 CA43AFB1
P 1750 3600
F 0 "C1" H 1790 3625 59  0000 L BNN
F 1 "100n" H 1790 3435 59  0000 L BNN
F 2 "servo_controller_1.2:C0603" H 1750 3600 50  0001 C CNN
F 3 "" H 1750 3600 50  0001 C CNN
	1    1750 3600
	1    0    0    -1  
$EndComp
$Comp
L servo_controller_1.2-eagle-import:SMD-CRYSTAL-16MHZ-8PF-20PPM-40R(2P-5.0X3.2MM) Y1
U 1 1 3C724C0C
P 1850 4200
F 0 "Y1" H 1750 4300 42  0000 L BNN
F 1 "20M" H 1750 4050 42  0000 L BNN
F 2 "servo_controller_1.2:X2-SMD-5.0X3.2X1.3MM" H 1850 4200 50  0001 C CNN
F 3 "" H 1850 4200 50  0001 C CNN
	1    1850 4200
	0    -1   -1   0   
$EndComp
$Comp
L servo_controller_1.2-eagle-import:C-USC0603 C5
U 1 1 7C75CA6A
P 1650 4000
F 0 "C5" H 1690 4025 59  0000 L BNN
F 1 "22" H 1690 3835 59  0000 L BNN
F 2 "servo_controller_1.2:C0603" H 1650 4000 50  0001 C CNN
F 3 "" H 1650 4000 50  0001 C CNN
	1    1650 4000
	0    1    1    0   
$EndComp
$Comp
L servo_controller_1.2-eagle-import:C-USC0603 C6
U 1 1 D3D49298
P 1650 4400
F 0 "C6" H 1690 4425 59  0000 L BNN
F 1 "22" H 1690 4235 59  0000 L BNN
F 2 "servo_controller_1.2:C0603" H 1650 4400 50  0001 C CNN
F 3 "" H 1650 4400 50  0001 C CNN
	1    1650 4400
	0    1    1    0   
$EndComp
$Comp
L servo_controller_1.2-eagle-import:C-USC0603 C4
U 1 1 65EC1BA2
P 850 3600
F 0 "C4" H 890 3625 59  0000 L BNN
F 1 "100n" H 890 3435 59  0000 L BNN
F 2 "servo_controller_1.2:C0603" H 850 3600 50  0001 C CNN
F 3 "" H 850 3600 50  0001 C CNN
	1    850  3600
	1    0    0    -1  
$EndComp
$Comp
L servo_controller_1.2-eagle-import:M03X22X3_SILK_SM ISP
U 1 1 C9FC6C07
P 2850 6000
F 0 "ISP" H 2650 6220 42  0000 L BNN
F 1 "M03X22X3_SILK_SM" H 2400 5700 42  0000 L BNN
F 2 "servo_controller_1.2:2X3" H 2850 6000 50  0001 C CNN
F 3 "" H 2850 6000 50  0001 C CNN
	1    2850 6000
	1    0    0    -1  
$EndComp
$Comp
L servo_controller_1.2-eagle-import:GND #GND6
U 1 1 F6847280
P 3250 6200
F 0 "#GND6" H 3250 6200 50  0001 C CNN
F 1 "GND" H 3150 6100 59  0000 L BNN
F 2 "" H 3250 6200 50  0001 C CNN
F 3 "" H 3250 6200 50  0001 C CNN
	1    3250 6200
	1    0    0    -1  
$EndComp
$Comp
L servo_controller_1.2-eagle-import:GND #GND7
U 1 1 C2693486
P 4950 1200
F 0 "#GND7" H 4950 1200 50  0001 C CNN
F 1 "GND" H 4850 1100 59  0000 L BNN
F 2 "" H 4950 1200 50  0001 C CNN
F 3 "" H 4950 1200 50  0001 C CNN
	1    4950 1200
	-1   0    0    1   
$EndComp
$Comp
L servo_controller_1.2-eagle-import:GND #GND11
U 1 1 5518330F
P 1450 5200
F 0 "#GND11" H 1450 5200 50  0001 C CNN
F 1 "GND" H 1350 5100 59  0000 L BNN
F 2 "" H 1450 5200 50  0001 C CNN
F 3 "" H 1450 5200 50  0001 C CNN
	1    1450 5200
	1    0    0    -1  
$EndComp
$Comp
L servo_controller_1.2-eagle-import:GND #GND12
U 1 1 8C4C494A
P 2350 2600
F 0 "#GND12" H 2350 2600 50  0001 C CNN
F 1 "GND" H 2250 2500 59  0000 L BNN
F 2 "" H 2350 2600 50  0001 C CNN
F 3 "" H 2350 2600 50  0001 C CNN
	1    2350 2600
	1    0    0    -1  
$EndComp
$Comp
L servo_controller_1.2-eagle-import:LEDCHIP-LED0603 ERR
U 1 1 E909F65F
P 4750 3700
F 0 "ERR" V 4890 3520 59  0000 L BNN
F 1 "LEDCHIP-LED0603" V 4850 3750 59  0000 L BNN
F 2 "servo_controller_1.2:CHIP-LED0603" H 4750 3700 50  0001 C CNN
F 3 "" H 4750 3700 50  0001 C CNN
	1    4750 3700
	1    0    0    -1  
$EndComp
$Comp
L servo_controller_1.2-eagle-import:R-US_R0603 R1
U 1 1 DDF01354
P 4550 3400
F 0 "R1" H 4400 3459 59  0000 L BNN
F 1 "1k" H 4600 3470 59  0000 L BNN
F 2 "servo_controller_1.2:R0603" H 4550 3400 50  0001 C CNN
F 3 "" H 4550 3400 50  0001 C CNN
	1    4550 3400
	1    0    0    -1  
$EndComp
$Comp
L servo_controller_1.2-eagle-import:GND #GND14
U 1 1 B9C9B342
P 4750 4100
F 0 "#GND14" H 4750 4100 50  0001 C CNN
F 1 "GND" H 4650 4000 59  0000 L BNN
F 2 "" H 4750 4100 50  0001 C CNN
F 3 "" H 4750 4100 50  0001 C CNN
	1    4750 4100
	1    0    0    -1  
$EndComp
$Comp
L servo_controller_1.2-eagle-import:NEXFET_SINGLECSD18537NQ5A Q1
U 1 1 22BC07EB
P 9350 3600
F 0 "Q1" H 9350 3800 59  0000 L BNN
F 1 "CSD18537NQ5A" H 9500 3750 59  0000 L BNN
F 2 "servo_controller_1.2:SON5X6" H 9350 3600 50  0001 C CNN
F 3 "" H 9350 3600 50  0001 C CNN
	1    9350 3600
	1    0    0    -1  
$EndComp
$Comp
L servo_controller_1.2-eagle-import:NEXFET_SINGLECSD18537NQ5A Q2
U 1 1 FC4D4FCD
P 9350 4200
F 0 "Q2" H 9350 4400 59  0000 L BNN
F 1 "NEXFET_SINGLECSD18537NQ5A" H 9350 3900 59  0001 L BNN
F 2 "servo_controller_1.2:SON5X6" H 9350 4200 50  0001 C CNN
F 3 "" H 9350 4200 50  0001 C CNN
	1    9350 4200
	1    0    0    -1  
$EndComp
$Comp
L servo_controller_1.2-eagle-import:NEXFET_SINGLECSD18537NQ5A Q3
U 1 1 9A1C1EBA
P 9350 5300
F 0 "Q3" H 9350 5500 59  0000 L BNN
F 1 "NEXFET_SINGLECSD18537NQ5A" H 9350 5000 59  0001 L BNN
F 2 "servo_controller_1.2:SON5X6" H 9350 5300 50  0001 C CNN
F 3 "" H 9350 5300 50  0001 C CNN
	1    9350 5300
	1    0    0    1   
$EndComp
$Comp
L servo_controller_1.2-eagle-import:NEXFET_SINGLECSD18537NQ5A Q4
U 1 1 22452E8B
P 9350 5900
F 0 "Q4" H 9350 6100 59  0000 L BNN
F 1 "NEXFET_SINGLECSD18537NQ5A" H 9350 5600 59  0001 L BNN
F 2 "servo_controller_1.2:SON5X6" H 9350 5900 50  0001 C CNN
F 3 "" H 9350 5900 50  0001 C CNN
	1    9350 5900
	1    0    0    1   
$EndComp
$Comp
L servo_controller_1.2-eagle-import:R-US_R2512 RSENSE
U 1 1 12B61805
P 8850 4700
F 0 "RSENSE" H 8700 4759 59  0000 L BNN
F 1 "0.01" H 8700 4570 59  0000 L BNN
F 2 "servo_controller_1.2:R2512" H 8850 4700 50  0001 C CNN
F 3 "" H 8850 4700 50  0001 C CNN
	1    8850 4700
	0    -1   -1   0   
$EndComp
$Comp
L servo_controller_1.2-eagle-import:GND #GND1
U 1 1 8DA2BB24
P 8850 5100
F 0 "#GND1" H 8850 5100 50  0001 C CNN
F 1 "GND" H 8750 5000 59  0000 L BNN
F 2 "" H 8850 5100 50  0001 C CNN
F 3 "" H 8850 5100 50  0001 C CNN
	1    8850 5100
	1    0    0    -1  
$EndComp
$Comp
L servo_controller_1.2-eagle-import:DRV8701 UNK8701
U 1 1 A11243A0
P 7450 4500
F 0 "UNK8701" H 7450 4500 50  0001 C CNN
F 1 "DRV8701" H 7450 4500 50  0000 C CNN
F 2 "servo_controller_1.2:VQFN24" H 7450 4500 50  0001 C CNN
F 3 "" H 7450 4500 50  0001 C CNN
	1    7450 4500
	1    0    0    -1  
$EndComp
$Comp
L servo_controller_1.2-eagle-import:GND #GND2
U 1 1 4877C9E2
P 10350 5100
F 0 "#GND2" H 10350 5100 50  0001 C CNN
F 1 "GND" H 10250 5000 59  0000 L BNN
F 2 "" H 10350 5100 50  0001 C CNN
F 3 "" H 10350 5100 50  0001 C CNN
	1    10350 5100
	1    0    0    -1  
$EndComp
$Comp
L servo_controller_1.2-eagle-import:R-US_R0603 R5
U 1 1 6293EBAF
P 6550 5200
F 0 "R5" H 6400 5259 59  0000 L BNN
F 1 "200k" H 6400 5070 59  0000 L BNN
F 2 "servo_controller_1.2:R0603" H 6550 5200 50  0001 C CNN
F 3 "" H 6550 5200 50  0001 C CNN
	1    6550 5200
	0    -1   -1   0   
$EndComp
$Comp
L servo_controller_1.2-eagle-import:C-USC0603 C7
U 1 1 CABD0D62
P 7950 3500
F 0 "C7" V 7925 3540 59  0000 L BNN
F 1 "1u" V 7915 3340 59  0000 L BNN
F 2 "servo_controller_1.2:C0603" H 7950 3500 50  0001 C CNN
F 3 "" H 7950 3500 50  0001 C CNN
	1    7950 3500
	0    1    1    0   
$EndComp
$Comp
L servo_controller_1.2-eagle-import:C-USC0603 C9
U 1 1 93F3FA2A
P 7450 3500
F 0 "C9" V 7425 3540 59  0000 L BNN
F 1 "100n" V 7415 3240 59  0000 L BNN
F 2 "servo_controller_1.2:C0603" H 7450 3500 50  0001 C CNN
F 3 "" H 7450 3500 50  0001 C CNN
	1    7450 3500
	0    1    1    0   
$EndComp
$Comp
L servo_controller_1.2-eagle-import:C-USC0603 C8
U 1 1 C1FD9C95
P 8050 3200
F 0 "C8" V 8075 3060 59  0000 R TNN
F 1 "100n" V 8185 3260 59  0000 R TNN
F 2 "servo_controller_1.2:C0603" H 8050 3200 50  0001 C CNN
F 3 "" H 8050 3200 50  0001 C CNN
	1    8050 3200
	-1   0    0    1   
$EndComp
$Comp
L servo_controller_1.2-eagle-import:R-US_R0603 R3
U 1 1 299CF91A
P 6950 3400
F 0 "R3" H 6800 3459 59  0000 L BNN
F 1 "1k" H 7000 3470 59  0000 L BNN
F 2 "servo_controller_1.2:R0603" H 6950 3400 50  0001 C CNN
F 3 "" H 6950 3400 50  0001 C CNN
	1    6950 3400
	1    0    0    -1  
$EndComp
$Comp
L servo_controller_1.2-eagle-import:R-US_R0603 R4
U 1 1 330872C6
P 6550 3400
F 0 "R4" H 6700 3341 59  0000 R TNN
F 1 "1k" H 6500 3330 59  0000 R TNN
F 2 "servo_controller_1.2:R0603" H 6550 3400 50  0001 C CNN
F 3 "" H 6550 3400 50  0001 C CNN
	1    6550 3400
	-1   0    0    1   
$EndComp
$Comp
L servo_controller_1.2-eagle-import:C-USC0603 C10
U 1 1 650B1D8D
P 5850 3700
F 0 "C10" V 5825 3740 59  0000 L BNN
F 1 "1u" V 5815 3540 59  0000 L BNN
F 2 "servo_controller_1.2:C0603" H 5850 3700 50  0001 C CNN
F 3 "" H 5850 3700 50  0001 C CNN
	1    5850 3700
	0    1    1    0   
$EndComp
$Comp
L servo_controller_1.2-eagle-import:C-USC0603 C11
U 1 1 5F67C8AF
P 5850 4000
F 0 "C11" V 5825 4040 59  0000 L BNN
F 1 "1u" V 5815 3840 59  0000 L BNN
F 2 "servo_controller_1.2:C0603" H 5850 4000 50  0001 C CNN
F 3 "" H 5850 4000 50  0001 C CNN
	1    5850 4000
	0    1    1    0   
$EndComp
$Comp
L servo_controller_1.2-eagle-import:GND #GND3
U 1 1 21137572
P 7550 5600
F 0 "#GND3" H 7550 5600 50  0001 C CNN
F 1 "GND" H 7450 5500 59  0000 L BNN
F 2 "" H 7550 5600 50  0001 C CNN
F 3 "" H 7550 5600 50  0001 C CNN
	1    7550 5600
	1    0    0    -1  
$EndComp
$Comp
L servo_controller_1.2-eagle-import:GND #GND4
U 1 1 12C122FD
P 6550 5600
F 0 "#GND4" H 6550 5600 50  0001 C CNN
F 1 "GND" H 6450 5500 59  0000 L BNN
F 2 "" H 6550 5600 50  0001 C CNN
F 3 "" H 6550 5600 50  0001 C CNN
	1    6550 5600
	1    0    0    -1  
$EndComp
$Comp
L servo_controller_1.2-eagle-import:GND #GND5
U 1 1 5B6A58CA
P 5450 3200
F 0 "#GND5" H 5450 3200 50  0001 C CNN
F 1 "GND" H 5350 3100 59  0000 L BNN
F 2 "" H 5450 3200 50  0001 C CNN
F 3 "" H 5450 3200 50  0001 C CNN
	1    5450 3200
	1    0    0    -1  
$EndComp
$Comp
L servo_controller_1.2-eagle-import:CPOL-USE5-8.5 C12
U 1 1 C9F266B1
P 9850 4800
F 0 "C12" H 9890 4825 59  0000 L BNN
F 1 "CPOL-USE5-8.5" H 9600 4950 59  0000 L BNN
F 2 "servo_controller_1.2:E5-8,5" H 9850 4800 50  0001 C CNN
F 3 "" H 9850 4800 50  0001 C CNN
	1    9850 4800
	1    0    0    -1  
$EndComp
$Comp
L servo_controller_1.2-eagle-import:CPOL-USE5-8.5 C13
U 1 1 E10CB6A7
P 9550 4800
F 0 "C13" H 9590 4825 59  0000 L BNN
F 1 "CPOL-USE5-8.5" H 9450 4500 59  0000 L BNN
F 2 "servo_controller_1.2:E5-8,5" H 9550 4800 50  0001 C CNN
F 3 "" H 9550 4800 50  0001 C CNN
	1    9550 4800
	1    0    0    -1  
$EndComp
$Comp
L servo_controller_1.2-eagle-import:R-US_R0603 R2
U 1 1 0CC8F4E9
P 5050 3300
F 0 "R2" H 4900 3359 59  0000 L BNN
F 1 "1k" H 5100 3370 59  0000 L BNN
F 2 "servo_controller_1.2:R0603" H 5050 3300 50  0001 C CNN
F 3 "" H 5050 3300 50  0001 C CNN
	1    5050 3300
	0    -1   -1   0   
$EndComp
$Comp
L servo_controller_1.2-eagle-import:LEDCHIP-LED0603 VIN
U 1 1 E041F3A1
P 5050 3700
F 0 "VIN" V 5190 3520 59  0000 L BNN
F 1 "LEDCHIP-LED0603" V 5275 3520 59  0000 L BNN
F 2 "servo_controller_1.2:CHIP-LED0603" H 5050 3700 50  0001 C CNN
F 3 "" H 5050 3700 50  0001 C CNN
	1    5050 3700
	1    0    0    -1  
$EndComp
$Comp
L servo_controller_1.2-eagle-import:M023.5MM MTR
U 1 1 88E2C7FC
P 9950 3900
F 0 "MTR" H 9850 4130 59  0000 L BNN
F 1 "M023.5MM" H 9850 3700 59  0000 L BNN
F 2 "servo_controller_1.2:SCREWTERMINAL-3.5MM-2" H 9950 3900 50  0001 C CNN
F 3 "" H 9950 3900 50  0001 C CNN
	1    9950 3900
	-1   0    0    1   
$EndComp
$Comp
L servo_controller_1.2-eagle-import:M023.5MM PSU
U 1 1 94B87DC1
P 10650 4700
F 0 "PSU" H 10550 4930 59  0000 L BNN
F 1 "M023.5MM" H 10550 4500 59  0000 L BNN
F 2 "servo_controller_1.2:SCREWTERMINAL-3.5MM-2" H 10650 4700 50  0001 C CNN
F 3 "" H 10650 4700 50  0001 C CNN
	1    10650 4700
	-1   0    0    1   
$EndComp
$Comp
L servo_controller_1.2-eagle-import:R-US_R0603 R13
U 1 1 E682A0EE
P 5350 1300
F 0 "R13" H 5200 1359 59  0000 L BNN
F 1 "330" H 5400 1370 59  0000 L BNN
F 2 "servo_controller_1.2:R0603" H 5350 1300 50  0001 C CNN
F 3 "" H 5350 1300 50  0001 C CNN
	1    5350 1300
	-1   0    0    1   
$EndComp
$Comp
L servo_controller_1.2-eagle-import:R-US_R0603 R14
U 1 1 E91243CA
P 5350 1600
F 0 "R14" H 5200 1659 59  0000 L BNN
F 1 "330" H 5400 1670 59  0000 L BNN
F 2 "servo_controller_1.2:R0603" H 5350 1600 50  0001 C CNN
F 3 "" H 5350 1600 50  0001 C CNN
	1    5350 1600
	-1   0    0    1   
$EndComp
$Comp
L servo_controller_1.2-eagle-import:R-US_R0603 R8
U 1 1 80905056
P 2850 1300
F 0 "R8" H 2700 1359 59  0000 L BNN
F 1 "330" H 2900 1370 59  0000 L BNN
F 2 "servo_controller_1.2:R0603" H 2850 1300 50  0001 C CNN
F 3 "" H 2850 1300 50  0001 C CNN
	1    2850 1300
	-1   0    0    1   
$EndComp
$Comp
L servo_controller_1.2-eagle-import:R-US_R0603 R9
U 1 1 92F88B81
P 2850 1500
F 0 "R9" H 2700 1559 59  0000 L BNN
F 1 "330" H 2900 1570 59  0000 L BNN
F 2 "servo_controller_1.2:R0603" H 2850 1500 50  0001 C CNN
F 3 "" H 2850 1500 50  0001 C CNN
	1    2850 1500
	-1   0    0    1   
$EndComp
$Comp
L servo_controller_1.2-eagle-import:R-US_R0603 R10
U 1 1 70B5946A
P 2850 1700
F 0 "R10" H 2700 1759 59  0000 L BNN
F 1 "330" H 2900 1770 59  0000 L BNN
F 2 "servo_controller_1.2:R0603" H 2850 1700 50  0001 C CNN
F 3 "" H 2850 1700 50  0001 C CNN
	1    2850 1700
	-1   0    0    1   
$EndComp
$Comp
L servo_controller_1.2-eagle-import:R-US_R0603 R11
U 1 1 369C72E5
P 3550 1700
F 0 "R11" H 3400 1759 59  0000 L BNN
F 1 "10k" H 3400 1570 59  0000 L BNN
F 2 "servo_controller_1.2:R0603" H 3550 1700 50  0001 C CNN
F 3 "" H 3550 1700 50  0001 C CNN
	1    3550 1700
	0    1    1    0   
$EndComp
$Comp
L servo_controller_1.2-eagle-import:MOSFET-NCH_SOT-23 Q5
U 1 1 A335FF6A
P 2850 2200
F 0 "Q5" H 3100 2000 59  0000 L BNN
F 1 "MOSFET-NCH_SOT-23" H 2500 2200 59  0001 L BNN
F 2 "servo_controller_1.2:SOT95P280X135-3N" H 2850 2200 50  0001 C CNN
F 3 "" H 2850 2200 50  0001 C CNN
	1    2850 2200
	-1   0    0    -1  
$EndComp
$Comp
L servo_controller_1.2-eagle-import:R-US_R0603 R12
U 1 1 F9C269AE
P 3150 2300
F 0 "R12" H 3000 2359 59  0000 L BNN
F 1 "10k" H 3000 2170 59  0000 L BNN
F 2 "servo_controller_1.2:R0603" H 3150 2300 50  0001 C CNN
F 3 "" H 3150 2300 50  0001 C CNN
	1    3150 2300
	0    1    1    0   
$EndComp
$Comp
L servo_controller_1.2-eagle-import:R-US_R0603 R7
U 1 1 5DDD930F
P 3550 2100
F 0 "R7" H 3400 2159 59  0000 L BNN
F 1 "330" H 3400 1970 59  0000 L BNN
F 2 "servo_controller_1.2:R0603" H 3550 2100 50  0001 C CNN
F 3 "" H 3550 2100 50  0001 C CNN
	1    3550 2100
	-1   0    0    1   
$EndComp
$Comp
L servo_controller_1.2-eagle-import:R-US_R0603 R6
U 1 1 11414319
P 6250 5000
F 0 "R6" H 6100 5059 59  0000 L BNN
F 1 "68k" H 6100 4870 59  0000 L BNN
F 2 "servo_controller_1.2:R0603" H 6250 5000 50  0001 C CNN
F 3 "" H 6250 5000 50  0001 C CNN
	1    6250 5000
	1    0    0    -1  
$EndComp
$EndSCHEMATC
