/*********************************************************************
 *
 *       Headers for Smart Input sensor Over Ethernet
 *
 *********************************************************************
 * FileName:        Main.h
 * Dependencies:    Compiler.h
 * Processor:       PIC32MX795F512L
 * Compiler:        Microchip C32 v2.00
 * Company:         RLH Industries, Inc.
 *
 * Author               Date         Comment
 *~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
 * Frank K. Yang	2/15/2015 
 ********************************************************************/
 
 
#ifndef _MAINDEMO_H
#define _MAINDEMO_H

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

void XEEReadStr2Buffer(DWORD Address, BYTE *Buffer, BYTE *Length);
XEE_RESULT XEEWrite1BYTE(DWORD address,BYTE val);
void XEEWriteStrWithLength(DWORD Address, BYTE *val);

void SimulateIOPortWithButton(void);
void DetectContact(void);
void DoAddEmail2Queue(void);
void DoData2EPPROM(void);
void ProcessContact(void);
void RecordEventTime(BYTE *ptr);
void SaveAlarmData2EEPROM(BYTE mContact);
void AddEmail2Queue(BYTE EmailType, BYTE NumberContact, BYTE Type);
void SetBit(BYTE *a,BYTE i);
void ClearBit(BYTE *a, BYTE i);
BOOL IsSet(const BYTE a, BYTE i);
void CheckPowerLinkAlarm(void);
void BerkeleyTCPClient(void);
void GenericUDPMulticastClient(void);
void GenericTCPClient(void);
void ConfigMulticastRemoteSockInfo(NODE_INFO *remoteSockInfo);
void BerkeleyTCPClient(void);
void PackMsg2SocketBuffer(void);
void RecordConnection(void);

#if defined(STACK_USE_DNPV3)
void DNPv3ReportIOStatus(void);
void InitDNPv3Data(void);
#endif

void InitModBus(void);
void InitSMTPData(void);
void InitSNTPData(void);
void InitReceiverData(void);
void InitContactData(void);
void InitBerkeleySocket(void);
void ResetBerkeleySocket(void);
void InitClock(void);
BYTE IsWrongTimeFormat(BYTE year, BYTE day, BYTE hour, BYTE min, BYTE sec);
void LEDControl(BYTE state);

#if !defined(SNMP_TRAP_DISABLED)
void InitTrapData(void);
void SetTrapCtrDataStructure(void);
void DoSNMPTrap(BYTE);
void AddTrap2Queue(BYTE, BYTE) ;//,BYTE);
void DoAddTrap2Queue(void);
#endif

extern BYTE BCDTOBYTE(BYTE bcd);
extern void ConfigFactoryDefault(void);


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
