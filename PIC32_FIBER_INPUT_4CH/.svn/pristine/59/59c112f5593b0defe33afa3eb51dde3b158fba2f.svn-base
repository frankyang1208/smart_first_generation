/*********************************************************************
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


void InitializeBoard(void);

void PostRecvMessage(void);
void ProcessOutputContact(void);
BYTE InputGet(void);
void OutputLight(BYTE state);

void ProcessInputContact(void);

void SetBit(BYTE *a,BYTE i);
void ClearBit(BYTE *a, BYTE i);
BYTE IsSet(const BYTE a, BYTE i);
void CheckPower(void);

void PackMsg2TxBuffer(void);


void ProcessLANTxPkt(void);

void ProcessLANRxPkt(void);

void ManageConnection(void);
void LEDControl(BYTE);


#endif // _MAINDEMO_H
