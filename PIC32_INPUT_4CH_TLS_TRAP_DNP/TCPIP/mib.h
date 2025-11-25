/*******************************************************************
 * FileName: mib.h
 * Processor:       PIC18,PIC24E, PIC24F, PIC24H, dsPIC30F, dsPIC33F, dsPIC33E,PIC32
 * Compiler:        Microchip C18, C30, C32
 * This file was automatically generated on Mon Mar 02 2020 01:46:55
 * by mib2bib utility.
 * This file contains 'C' defines for dynamic OIDs and AgentID only.
 * Do not modify this file manually.
 * Include this file in your application source file that handles SNMP callbacks and TRAP.
 * 
 * Software License Agreement
 *
 * Copyright (C) 2012 Microchip Technology Inc.  All rights
 * reserved.
 *
 * Microchip licenses to you the right to use, modify, copy, and 
  * distribute: 
 * (i)  the Software when embedded on a Microchip microcontroller or 
 *      digital signal controller product ("Device") which is 
 *      integrated into Licensee's product; or 
 * (ii) ONLY the Software driver source files ENC28J60.c, ENC28J60.h,
 *		ENCX24J600.c and ENCX24J600.h ported to a non-Microchip device
 *		used in conjunction with a Microchip ethernet controller for
 *		the sole purpose of interfacing with the ethernet controller.
 *
 * You should refer to the license agreement accompanying this 
 * Software for additional information regarding your rights and 
 * obligations.
 *
 * THE SOFTWARE AND DOCUMENTATION ARE PROVIDED "AS IS" WITHOUT
 * WARRANTY OF ANY KIND, EITHER EXPRESS OR IMPLIED, INCLUDING WITHOUT
 * LIMITATION, ANY WARRANTY OF MERCHANTABILITY, FITNESS FOR A 
 * PARTICULAR PURPOSE, TITLE AND NON-INFRINGEMENT. IN NO EVENT SHALL
 * MICROCHIP BE LIABLE FOR ANY INCIDENTAL, SPECIAL, INDIRECT OR
 * CONSEQUENTIAL DAMAGES, LOST PROFITS OR LOST DATA, COST OF
 * PROCUREMENT OF SUBSTITUTE GOODS, TECHNOLOGY OR SERVICES, ANY CLAIMS
 * BY THIRD PARTIES (INCLUDING BUT NOT LIMITED TO ANY DEFENSE 
 * THEREOF), ANY CLAIMS FOR INDEMNITY OR CONTRIBUTION, OR OTHER 
 * SIMILAR COSTS, WHETHER ASSERTED ON THE BASIS OF CONTRACT, TORT
 * (INCLUDING NEGLIGENCE), BREACH OF WARRANTY, OR OTHERWISE.
 *
 *******************************************************************/
#define SYS_DESCR      200			//43.6.1.2.1.1.1 :  READONLY ASCII_STRING.
#define RLH      255		// This is an Agent ID for use in SNMPNotify() only.
#define SYS_UP_TIME      201			//43.6.1.2.1.1.3 :  READONLY TIME_TICKS.
#define SYS_CONTACT      202			//43.6.1.2.1.1.4 :  READONLY ASCII_STRING.
#define SYS_NAME      203			//43.6.1.2.1.1.5 :  READONLY ASCII_STRING.
#define SYS_LOCATION      204			//43.6.1.2.1.1.6 :  READONLY ASCII_STRING.
#define MAC      1			//43.6.1.4.1.38714.1.1.1 :  READONLY ASCII_STRING.
#define My_HostName      2			//43.6.1.4.1.38714.1.1.2 :  READWRITE ASCII_STRING.
#define EnableDHCP      3			//43.6.1.4.1.38714.1.1.3 :  READWRITE BYTE.
#define My_IP_Address      4			//43.6.1.4.1.38714.1.1.4 :  READWRITE IP_ADDRESS.
#define My_Gateway      5			//43.6.1.4.1.38714.1.1.5 :  READWRITE IP_ADDRESS.
#define Subnet_Mask      6			//43.6.1.4.1.38714.1.1.6 :  READWRITE IP_ADDRESS.
#define Primary_DNS      7			//43.6.1.4.1.38714.1.1.7 :  READWRITE IP_ADDRESS.
#define Secondary_DNS      8			//43.6.1.4.1.38714.1.1.8 :  READWRITE IP_ADDRESS.
#define EMAIL_SERVER      9			//43.6.1.4.1.38714.1.2.1 :  READWRITE ASCII_STRING.
#define EMAIL_SMTP_PORT      10			//43.6.1.4.1.38714.1.2.2 :  READWRITE DWORD.
#define EMAIL_ENABLESSL      11			//43.6.1.4.1.38714.1.2.3 :  READWRITE BYTE.
#define EMAIL_USENAME      12			//43.6.1.4.1.38714.1.2.4 :  READWRITE ASCII_STRING.
#define EMAIL_FROM      14			//43.6.1.4.1.38714.1.2.6 :  READWRITE ASCII_STRING.
#define EMAIL_TO      15			//43.6.1.4.1.38714.1.2.7 :  READWRITE ASCII_STRING.
#define EMAIL_CC      16			//43.6.1.4.1.38714.1.2.8 :  READWRITE ASCII_STRING.
#define EMAIL_EnableTEST      17			//43.6.1.4.1.38714.1.2.9 :  READWRITE BYTE.
#define SYNC      18			//43.6.1.4.1.38714.1.3.1 :  READWRITE BYTE.
#define NTP_SERVER      20			//43.6.1.4.1.38714.1.3.3 :  READWRITE ASCII_STRING.
#define NTP_PORT      21			//43.6.1.4.1.38714.1.3.4 :  READWRITE DWORD.
#define TIMEZONE      22			//43.6.1.4.1.38714.1.3.5 :  READWRITE BYTE.
#define DAYLIGHT      23			//43.6.1.4.1.38714.1.3.6 :  READWRITE BYTE.
#define SNMPPORT      24			//43.6.1.4.1.38714.1.4.1.1 :  READWRITE DWORD.
#define SNMPV2ENABLE      25			//43.6.1.4.1.38714.1.4.2.1 :  READWRITE BYTE.
#define READCOMM1      26			//43.6.1.4.1.38714.1.4.2.2 :  READWRITE ASCII_STRING.
#define READCOMM2      27			//43.6.1.4.1.38714.1.4.2.3 :  READWRITE ASCII_STRING.
#define WRITECOMM1      28			//43.6.1.4.1.38714.1.4.2.4 :  READWRITE ASCII_STRING.
#define WRITECOMM2      29			//43.6.1.4.1.38714.1.4.2.5 :  READWRITE ASCII_STRING.
#define SNMPV3ENABLE      30			//43.6.1.4.1.38714.1.4.3.1 :  READWRITE BYTE.
#define USMUSER      31			//43.6.1.4.1.38714.1.4.3.2 :  READWRITE ASCII_STRING.
#define SNMPV3AUTH      32			//43.6.1.4.1.38714.1.4.3.3 :  READWRITE BYTE.
#define AUTHKEY      33			//43.6.1.4.1.38714.1.4.3.4 :  READWRITE ASCII_STRING.
#define SNMPV3PRIV      34			//43.6.1.4.1.38714.1.4.3.5 :  READWRITE BYTE.
#define PRIVKEY      35			//43.6.1.4.1.38714.1.4.3.6 :  READWRITE ASCII_STRING.
#define ENGINE_ID      36			//43.6.1.4.1.38714.1.4.3.7 :  READONLY ASCII_STRING.
#define ENGINE_BOOT      37			//43.6.1.4.1.38714.1.4.3.8 :  READONLY DWORD.
#define ENGINE_TIME      38			//43.6.1.4.1.38714.1.4.3.9 :  READONLY DWORD.
#define ENGINE_MAX_MSG      39			//43.6.1.4.1.38714.1.4.3.10 :  READONLY WORD.
#define TRAP_RECEIVER_ENABLED      40			//43.6.1.4.1.38714.1.4.4.1 :  READWRITE BYTE.
#define TRAPPORT      41			//43.6.1.4.1.38714.1.4.4.2 :  READWRITE DWORD.
#define TRAP_RECEIVER_IP      42			//43.6.1.4.1.38714.1.4.4.3 :  READWRITE IP_ADDRESS.
#define TRAP_COMMUNITY      43			//43.6.1.4.1.38714.1.4.4.4 :  READWRITE ASCII_STRING.
#define TRAPPORT2      130			//43.6.1.4.1.38714.1.4.4.5 :  READWRITE DWORD.
#define TRAP_RECEIVER2_IP      131			//43.6.1.4.1.38714.1.4.4.6 :  READWRITE IP_ADDRESS.
#define TRAP_COMMUNITY2      132			//43.6.1.4.1.38714.1.4.4.7 :  READWRITE ASCII_STRING.
#define DNP_ENABLE      44			//43.6.1.4.1.38714.1.5.1 :  READWRITE BYTE.
#define DNP_UNSOL      45			//43.6.1.4.1.38714.1.5.2 :  READWRITE BYTE.
#define DNP_SYN      47			//43.6.1.4.1.38714.1.5.4 :  READWRITE BYTE.
#define DNP_CLA      48			//43.6.1.4.1.38714.1.5.5 :  READWRITE BYTE.
#define DNP_SADR      49			//43.6.1.4.1.38714.1.5.6 :  READWRITE WORD.
#define DNP_DADR      50			//43.6.1.4.1.38714.1.5.7 :  READWRITE WORD.
#define DNP_PORT      51			//43.6.1.4.1.38714.1.5.8 :  READWRITE DWORD.
#define DNP_TO      52			//43.6.1.4.1.38714.1.5.9 :  READWRITE WORD.
#define MODBUS      53			//43.6.1.4.1.38714.1.6.1 :  READWRITE BYTE.
#define MBPORT      54			//43.6.1.4.1.38714.1.6.2 :  READWRITE DWORD.
#define MBLEN      55			//43.6.1.4.1.38714.1.6.3 :  READWRITE BYTE.
#define MBADDR      56			//43.6.1.4.1.38714.1.6.4 :  READWRITE WORD.
#define SYSRESET      57			//43.6.1.4.1.38714.1.7.1 :  READWRITE BYTE.
#define PRODUCT_NAME      210			//43.6.1.4.1.38714.3.1 :  READONLY ASCII_STRING.
#define PRODUCT_VERSION      211			//43.6.1.4.1.38714.3.2 :  READONLY ASCII_STRING.
#define Contact1S      60			//43.6.1.4.1.38714.3.4.1 :  READONLY BYTE.
#define Contact2S      61			//43.6.1.4.1.38714.3.4.2 :  READONLY BYTE.
#define Contact3S      62			//43.6.1.4.1.38714.3.4.3 :  READONLY BYTE.
#define Contact4S      63			//43.6.1.4.1.38714.3.4.4 :  READONLY BYTE.
#define NO1ISEMAIL      70			//43.6.1.4.1.38714.3.5.1.1 :  READWRITE BYTE.
#define NO1SUB      71			//43.6.1.4.1.38714.3.5.1.2 :  READWRITE ASCII_STRING.
#define NO1REV      72			//43.6.1.4.1.38714.3.5.1.3 :  READWRITE BYTE.
#define NO1Comment      73			//43.6.1.4.1.38714.3.5.1.4 :  READWRITE ASCII_STRING.
#define NO2ISEMAIL      74			//43.6.1.4.1.38714.3.5.2.1 :  READWRITE BYTE.
#define NO2SUB      75			//43.6.1.4.1.38714.3.5.2.2 :  READWRITE ASCII_STRING.
#define NO2REV      76			//43.6.1.4.1.38714.3.5.2.3 :  READWRITE BYTE.
#define NO2Comment      77			//43.6.1.4.1.38714.3.5.2.4 :  READWRITE ASCII_STRING.
#define NO3ISEMAIL      78			//43.6.1.4.1.38714.3.5.3.1 :  READWRITE BYTE.
#define NO3SUB      79			//43.6.1.4.1.38714.3.5.3.2 :  READWRITE ASCII_STRING.
#define NO3REV      80			//43.6.1.4.1.38714.3.5.3.3 :  READWRITE BYTE.
#define NO3Comment      81			//43.6.1.4.1.38714.3.5.3.4 :  READWRITE ASCII_STRING.
#define NO4ISEMAIL      82			//43.6.1.4.1.38714.3.5.4.1 :  READWRITE BYTE.
#define NO4SUB      83			//43.6.1.4.1.38714.3.5.4.2 :  READWRITE ASCII_STRING.
#define NO4REV      84			//43.6.1.4.1.38714.3.5.4.3 :  READWRITE BYTE.
#define NO4Comment      85			//43.6.1.4.1.38714.3.5.4.4 :  READWRITE ASCII_STRING.
#define SYNEVENT      100			//43.6.1.4.1.38714.3.6.1 :  READWRITE BYTE.
#define MULTICAST      101			//43.6.1.4.1.38714.3.6.2 :  READWRITE BYTE.
#define Uni_IP1      102			//43.6.1.4.1.38714.3.6.3.1 :  READWRITE IP_ADDRESS.
#define UniPort1      103			//43.6.1.4.1.38714.3.6.3.2 :  READWRITE DWORD.
#define UniState1      104			//43.6.1.4.1.38714.3.6.3.3 :  READONLY BYTE.
#define ENABLE_ALL      105			//43.6.1.4.1.38714.3.6.3.4.1 :  READWRITE BYTE.
#define ENABLE_IN1      106			//43.6.1.4.1.38714.3.6.3.4.2 :  READWRITE BYTE.
#define ENABLE_IN2      107			//43.6.1.4.1.38714.3.6.3.4.3 :  READWRITE BYTE.
#define ENABLE_IN3      108			//43.6.1.4.1.38714.3.6.3.4.4 :  READWRITE BYTE.
#define ENABLE_IN4      109			//43.6.1.4.1.38714.3.6.3.4.5 :  READWRITE BYTE.
#define Multi_IP      114			//43.6.1.4.1.38714.3.6.4.1 :  READWRITE IP_ADDRESS.
#define MultiPort      115			//43.6.1.4.1.38714.3.6.4.2 :  READWRITE DWORD.
#define ENABLE_LINKALARM      116			//43.6.1.4.1.38714.3.6.5.1 :  READWRITE BYTE.
#define INPUTNotify      127			//43.6.1.4.1.38714.3.7 :  READONLY BYTE.
