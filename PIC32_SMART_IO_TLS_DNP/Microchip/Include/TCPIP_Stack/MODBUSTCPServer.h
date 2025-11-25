/*********************************************************************
 *
 *	MODBUS TCP Server Example Application
 *      Module for Microchip TCP/IP Stack
 *      -Implements an MODBUS Server over TCP on port 502
 *
 *********************************************************************
 * FileName:        MODBUSTCPServer.c
 * Dependencies:    TCP
 * Processor:       PIC24F
				
 * Company:         RLH Industries, Inc.
 *
 * Author               Date    	Comment
 *~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
 * Frank K. Yang     12/1/13           Original
 * 
 *                                  
 *~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
 *
 *   
 *
 ********************************************************************/

#ifndef __MODBUSTCP_H
#define __MODBUSTCP_H

#include "TCPIPConfig.h"

#include "TCPIP_Stack/TCPIP.h"

// Defines which port the server will listen on
#define MODBUS_PORT         502

//Define for buffer size
#define REG_SIZE          8
#define MODBUS_RX_BUFFER_SIZE   40
#define MODBUS_TX_BUFFER_SIZE   40



//Modbus Functions
#define	READCOIL		  1    // read contact state
#define READDISCRETEINPUTS        2    //read ip's alarm state
#define READHOLDINGREGISTERS      3
#define	WRITESINGLECOIL		        5    // Write single coil 
#define	WRITESINGLEREGISTER	      6
#define	WRITEMULTIPLECOILS        15
#define	WRITEMULTIPLEREGISTER     16

//Modbus Errors
#define ILLEGAL_FUNCTION_CODE   0x01u
#define ILLEGAL_DATA_ADDRESS    0x02u
#define ILLEGAL_DATA_LEN        0x03u
#define ILLEGAL_DATA_VALUE      0x04u

//Position of the data in the frame
#define MODBUS_UNITID           6
#define MODBUS_FUNCTIONCODE     7
#define MODBUS_BYTE_COUNT       8
#define MODBUS_DATASTART       13
#define MODBUS_EXCEPTIONCODE    8


//number of words available for READ HOLDING REGISTER
#define MAX_REG_SIZE 50u //is it same as HOLDING REG SIZE

//Modbus command structure
typedef struct
{
    WORD_VAL TransactionID;       //Transaction ID
    WORD_VAL ProtocolID;          //Protocol ID
    WORD Length;                  //Length
    BYTE UnitID;                  //Unit ID
    BYTE FunctionCode;            //Function code
    WORD_VAL StartAddress;        //Starting register address
    WORD_VAL NumberOfRegister;    //Number of registers
} _MODBUS_COMMAND;                //MODBUS_COMMAND

_MODBUS_COMMAND MODBUS_COMMAND;

typedef struct
{
    BYTE Val;
    BYTE Addr;

} WORD_VAL1, WORD_BITS1;

//Function Prototypes
void MODBUSTCPServer(void);
void ProcessReceivedMessage(void);
void ModbusError(unsigned char ErrNum);
void ReadSingleCoil(void);
void ReadHoldingRegisters(void);
void WriteMultipleRegister(void);
void WriteSingleRegister(void);
void ReadDiscreteInputs(void);
void WriteSingleCoil(void);
void WriteMultipleCoils(void);


extern void SetBit(BYTE *a,BYTE i);
extern void ClearBit(BYTE *a, BYTE i);
extern BYTE IsSet(const BYTE a, BYTE i);
extern XEE_RESULT XEEWrite1BYTE(DWORD address,BYTE val);
#endif
