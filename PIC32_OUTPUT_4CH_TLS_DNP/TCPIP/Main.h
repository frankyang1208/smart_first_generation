/*********************************************************************
 *
 *                  Headers for TCPIP Demo App
 *
 *********************************************************************
 * FileName:        MainDemo.h
 * Dependencies:    Compiler.h
 * Processor:       PIC18, PIC24F, PIC24H, dsPIC30F, dsPIC33F, PIC32
 * Compiler:        Microchip C32 v1.05 or higher
 *					Microchip C30 v3.12 or higher
 *					Microchip C18 v3.30 or higher
 *					HI-TECH PICC-18 PRO 9.63PL2 or higher
 * Company:         Microchip Technology, Inc.
 *
 * Software License Agreement
 *
 * Copyright (C) 2002-2010 Microchip Technology Inc.  All rights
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
 *
 * Author               Date    Comment
 *~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
 * Frank K. Yang	Jun/26/13 Copied from MainDemo.c
 ********************************************************************/
#ifndef _MAINDEMO_H
#define _MAINDEMO_H

#define BAUD_RATE       (19200)		// bps


#if !defined(THIS_IS_STACK_APPLICATION)
	extern BYTE AN0String[8];
#endif


void SaveAppConfig(const APP_CONFIG *AppConfig);
void InitAppConfig(void);

void InitializeBoard(void);


void SMTP(void);

void XEEReadStr2Buffer(DWORD Address, BYTE *Buffer, BYTE *Length);
BYTE XEERead1BYTE(DWORD address);
void MODBUSTCPServer(void);


void ReadEPROMSuccessFlag(void);
void ReadSysDataFromEPROM(void);

void SwitchLED(BYTE LED_NO, BYTE flag);

extern APP_CONFIG AppConfig;

//extern IP_ADDR Listening_IP[];
//extern IP_ADDR LeaveMulticastIP;

//extern IP_ADDR Listening_IP[];
void XEEReadStr2Buffer(DWORD Address, BYTE *Buffer, BYTE *Length);
XEE_RESULT XEEWrite1BYTE(DWORD address,BYTE val);
void XEEWriteStrWithLength(DWORD Address, BYTE *val);

void PostRxMessage(IP_ADDR *mIP);
void ProcessContact(void);
void DoData2EPPROM(void);
void DoAddEmail2Queue(void);
void RecordEventTime(BYTE *ptr);
void SaveAlarmData2EEPROM(BYTE mContact, IP_ADDR mIP);
void AddEmail2Queue(BYTE EmailType, BYTE NumberContact, BYTE Type, IP_ADDR mIP);
void SetBit(BYTE *a,BYTE i);
void ClearBit(BYTE *a, BYTE i);
BYTE IsSet(const BYTE a, BYTE i);
void CheckPowerLink(void);
void BerkeleyTCPServer(void);
void GenericTCPServer(void);
void RecordConnection(void);

void InitContactData(void);
void InitListeningData(void);
void InitModBus(void);
void InitSMTPData(void);
void InitSNTPData(void);
void InitAppSocket(void);
void InitDNPv3Data(void);
void ResetAppSocket(void);
void InitClock(void);
void ControlLED(BYTE cmd, BYTE Contact, BOOL state);
void ContactControl(BYTE state);
BYTE IsWrongTimeFormat(BYTE year, BYTE day, BYTE hour, BYTE min, BYTE sec);

#if !defined(SNMP_TRAP_DISABLED)
void InitTrapData(void);
void SetTrapCtrDataStructure(void);
void DoSNMPTrap(BYTE);
void AddTrap2Queue(BYTE, BYTE) ;//, BYTE);
#endif

void DNPv3ReportIOStatus(void);
void GenericUDPMulticastServer(void);
BYTE IsBuiltConnection(void);

extern BYTE BCDTOBYTE(BYTE bcd);
extern void ConfigFactoryDefault(void);

BOOL ParseTrapRawData(BYTE t_data, const BYTE ibuff[], BYTE *obuff);
void BasicEncodingRule_Single_Data(DWORD idata, BYTE *oid, BYTE *datalen);
void test();
void PrintOID(BYTE type, const BYTE ibuff[], BYTE *obuff);





// Define a header structure for validating the AppConfig data structure in EEPROM/Flash
typedef struct
{
	unsigned short wConfigurationLength;	// Number of bytes saved in EEPROM/Flash (sizeof(APP_CONFIG))
	unsigned short wOriginalChecksum;		// Checksum of the original AppConfig defaults as loaded from ROM (to detect when to wipe the EEPROM/Flash record of AppConfig due to a stack change, such as when switching from Ethernet to Wi-Fi)
	unsigned short wCurrentChecksum;		// Checksum of the current EEPROM/Flash data.  This protects against using corrupt values if power failure occurs while writing them and helps detect coding errors in which some other task writes to the EEPROM in the AppConfig area.
} NVM_VALIDATION_STRUCT;


// An actual function defined in MainDemo.c for displaying the current IP 
// address on the UART and/or LCD.
//void DisplayIPValue(IP_ADDR IPVal);


#endif // _MAINDEMO_H
