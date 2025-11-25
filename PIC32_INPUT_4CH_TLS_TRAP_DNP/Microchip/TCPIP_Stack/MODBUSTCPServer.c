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
#define __MODBUSTCPSERVER_C

#include "TCPIPConfig.h"

#if defined(STACK_USE_MODBUS_TCP_SERVER)

#include "TCPIP_Stack/TCPIP.h"
#include "TCPIP_Stack/MODBUSTCPServer.h"
//#include "main.h"
#include "application.h"


static BYTE iLlegal_Function;

BYTE MODBUS_RX[MODBUS_RX_BUFFER_SIZE];                //MODBUS TCP buffer
BYTE MODBUS_TX[MODBUS_TX_BUFFER_SIZE];          //Buffer to transfer MODBUS response
BYTE IsChangedModbusPort;
WORD MODBUS_Port;
BYTE MODBUS_len;
WORD MODBUS_Base;




/*****************************************************************************
  Function:
	void MODBUSTCPServer(void)

  Summary:
	Implements a MODBUS_RX TCP Server.

  Precondition:
	TCP is initialized.

 *   Parameters:
	None

  Returns:
  	None
  ***************************************************************************/
void MODBUSTCPServer(void)
{
    WORD w;
    WORD wMaxGet;

    static TCP_SOCKET	MySocket;
    static enum _MODBUSTCPServerState
    {
            SM_HOME = 0,
            SM_RECEIVEDATA,
    } MODBUSTCPServerState = SM_HOME;

    switch(MODBUSTCPServerState)
    {
            case SM_HOME:
                    // Allocate a socket for this server to listen and accept connections on
                    MySocket = TCPOpen(0, TCP_OPEN_SERVER, MODBUS_Port, TCP_PURPOSE_MODBUS_TCP_SERVER);
                    if(MySocket == INVALID_SOCKET)
                            return;

                    MODBUSTCPServerState = SM_RECEIVEDATA;
                    break;

            case SM_RECEIVEDATA:
                    // See if anyone is connected to us
                    if (IsChangedModbusPort)
                       {
                       	  TCPClose(MySocket);
                       	  MODBUSTCPServerState = SM_HOME;
                       	  IsChangedModbusPort = FALSE;
                       	  break;
                       }
                       
                    if(!TCPIsConnected(MySocket))
                            return;

                    // Figure out how many bytes have been received and how many we can transmit.
                    wMaxGet = TCPIsGetReady(MySocket);	// Get TCP RX FIFO byte count
                    if(wMaxGet!=0)
                    {
                        TCPGetArray(MySocket, &MODBUS_RX[0], wMaxGet);
                        ProcessReceivedMessage();

                        switch (MODBUS_COMMAND.FunctionCode)
                        {
                            
                            case READCOIL:
                                ReadSingleCoil();
                                
                                if (!(MODBUS_TX[MODBUS_FUNCTIONCODE] == 0x81))
                                {
                                   w = 10;
                                   
                                }
                                else w = 9;
                                TCPPutArray(MySocket, MODBUS_TX, w);
                                break;
                            /*****
                            case READDISCRETEINPUTS:
                                ReadDiscreteInputs();
                                if (!(MODBUS_TX[MODBUS_FUNCTIONCODE] == 0x82))
                                {
                                   w = 10;
                                   
                                }
                                else w = 9;
                                TCPPutArray(MySocket, MODBUS_TX, w);
                                break;
                            
                            
                            case WRITEMULTIPLEREGISTER:

                                //Assemble the data
                                WriteMultipleRegister();

                                //Test if server sends Exception error to the client
                                if (!(MODBUS_TX[MODBUS_FUNCTIONCODE] == 0x90))
                                {
                                    w = 12;
                                }
                                else w = 9;
                                
                                TCPPutArray(MySocket, MODBUS_TX, w);
                                break;
                                

                            case WRITESINGLEREGISTER:

                                //Assemble the data
                                WriteSingleRegister();

                                //Test if server sends Exception error to the client
                                if (!(MODBUS_TX[MODBUS_FUNCTIONCODE] == 0x86))
                                {
                                    w = 12;
                                }
                                else w = 9;
                                TCPPutArray(MySocket, MODBUS_TX, w);
                                break;
                                *****/
                        }

                    }
                    // If the client requested a function which is not supported by this server
                    if(iLlegal_Function)
                    {
                        TCPPutArray(MySocket, MODBUS_TX, 9);
                        iLlegal_Function = 0;
                    }

                    break;
            }
}

#endif //#if defined(STACK_USE_GENERIC_TCP_SERVER_EXAMPLE)


/*****************************************************************************
  Function:
	void ProcessReceivedMessage(void)

  Summary:
        Decodes Modbus commands. 
        Also, tests if this server supports the requested Modbus command

 *   Parameters:
	None

  Returns:
  	None
  ***************************************************************************/

//Function Definition
void ProcessReceivedMessage(void)
{

    //Transaction Identifier
    MODBUS_COMMAND.TransactionID.v[1] = MODBUS_RX[0];
    MODBUS_COMMAND.TransactionID.v[0] = MODBUS_RX[1];
    //Protocol Identifier
    MODBUS_COMMAND.ProtocolID.v[1] = MODBUS_RX[2];
    MODBUS_COMMAND.ProtocolID.v[0] = MODBUS_RX[3];
    //Number of bytes to receive
    MODBUS_COMMAND.Length = MODBUS_RX[5];
    //Unit Identifier
    MODBUS_COMMAND.UnitID = MODBUS_RX[6];
    //Function code
    MODBUS_COMMAND.FunctionCode = MODBUS_RX[7];
    //Address
    MODBUS_COMMAND.StartAddress.v[1] = MODBUS_RX[8];
    MODBUS_COMMAND.StartAddress.v[0] = MODBUS_RX[9];
    //Number of Register or Quantity
    MODBUS_COMMAND.NumberOfRegister.v[1] = MODBUS_RX[10];
    MODBUS_COMMAND.NumberOfRegister.v[0] = MODBUS_RX[11];

     //Verify the function code
    if  (MODBUS_COMMAND.FunctionCode != READCOIL)
    {
        ModbusError(ILLEGAL_FUNCTION_CODE);
        memcpy(MODBUS_TX, MODBUS_RX, 9);
        iLlegal_Function = 1;
        return;
    }
    
    //if (MODBUS_COMMAND.StartAddress.Val != MODBUS_Base)
    //	{
    //		ModbusError(ILLEGAL_DATA_ADDRESS);
    //    memcpy(MODBUS_TX, MODBUS_RX, 9);
    //    iLlegal_Function = 2;
    //    return;
   // 		
   // 	}
}

//Read Contact state and IP alarm state, total 2 bytes
void ReadSingleCoil(void)
{
    BYTE start,i,len;
    BYTE code = 0;
    
    //Verify that the data can be sent
    if(MODBUS_COMMAND.StartAddress.Val < MODBUS_Base || MODBUS_COMMAND.StartAddress.Val > MODBUS_Base + MODBUS_len ||
    	MODBUS_COMMAND.StartAddress.Val + MODBUS_COMMAND.NumberOfRegister.Val > MODBUS_Base + MODBUS_len)
    {
        ModbusError(ILLEGAL_DATA_ADDRESS);
        return;
    }
    
    MODBUS_RX[5] = 0x04;
    	
    MODBUS_RX[7] = 0x01;

    MODBUS_RX[8] = 1; //Byte Count
    
    start = MODBUS_COMMAND.StartAddress.Val - MODBUS_Base;
    len = MODBUS_COMMAND.NumberOfRegister.Val;
    
    for (i=0; i< len; i++)
    {
        if(Contact_CurrState[start + i])
                SetBit(&code,i);
    }
   
    MODBUS_RX[9] = code; 
    
    memcpy(MODBUS_TX, MODBUS_RX, 10);
   
}




//Modbus Error
void ModbusError(unsigned char ExceptionCode)
{

    MODBUS_RX[4]=0x00;
    MODBUS_RX[5]=0x03;
    MODBUS_RX[MODBUS_FUNCTIONCODE]+=0x80;
    MODBUS_RX[MODBUS_EXCEPTIONCODE]=ExceptionCode;

     //Copy MODBUS_RX into MODBUS_TX and send MODBUS_TX as response
    memcpy(MODBUS_TX, MODBUS_RX, 9);

}



