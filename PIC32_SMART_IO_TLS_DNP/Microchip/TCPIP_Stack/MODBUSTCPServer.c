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
BYTE MODBUS_len1;
WORD MODBUS_Base1;
BYTE MODBUS_len2;
WORD MODBUS_Base2;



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
                                
                            case WRITESINGLECOIL:
                              	  WriteSingleCoil();
                              	  if (!(MODBUS_TX[MODBUS_FUNCTIONCODE] == 0x85))
                                     w = 12;
                                  else 
                                  	  w = 9;
                                  TCPPutArray(MySocket, MODBUS_TX, w);
                              	  break;
                              	  
                            case WRITEMULTIPLECOILS:
                              	  WriteMultipleCoils();
                              	  if (!(MODBUS_TX[MODBUS_FUNCTIONCODE] == 0x8F))
                                     w = 12;
                                  else 
                                  	  w = 9;
                                  TCPPutArray(MySocket, MODBUS_TX, w);
                              	  break;    
                              	      
                            case READDISCRETEINPUTS:
                                ReadDiscreteInputs();
                                if (!(MODBUS_TX[MODBUS_FUNCTIONCODE] == 0x82))
                                {
                                   w = 10;
                                }
                                else w = 9;
                                TCPPutArray(MySocket, MODBUS_TX, w);
                                break;
                                
                            case READHOLDINGREGISTERS:
                                ReadHoldingRegisters();
                                if (!(MODBUS_TX[MODBUS_FUNCTIONCODE] == 0x83))
                                {
                                  w = 0x09 + MODBUS_TX[8];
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
    if(!((MODBUS_COMMAND.FunctionCode == WRITESINGLEREGISTER)   ||
         (MODBUS_COMMAND.FunctionCode == WRITEMULTIPLEREGISTER) ||
         (MODBUS_COMMAND.FunctionCode == READDISCRETEINPUTS)    ||
         (MODBUS_COMMAND.FunctionCode == READCOIL)              ||
         (MODBUS_COMMAND.FunctionCode == WRITEMULTIPLECOILS)    ||
         (MODBUS_COMMAND.FunctionCode == WRITESINGLECOIL)       ||
         (MODBUS_COMMAND.FunctionCode == READHOLDINGREGISTERS)))
    {
        ModbusError(ILLEGAL_FUNCTION_CODE);
        memcpy(MODBUS_TX, MODBUS_RX, 9);
        iLlegal_Function = 1;
        return;
    }
}

//
void ReadSingleCoil(void)    //output contact state
{
    BYTE start,i,len;
    BYTE code = 0;
    
    //Verify that the data can be sent
    if(MODBUS_COMMAND.StartAddress.Val < MODBUS_Base1 || MODBUS_COMMAND.StartAddress.Val > MODBUS_Base1 + MODBUS_len1||
    	MODBUS_COMMAND.StartAddress.Val + MODBUS_COMMAND.NumberOfRegister.Val > MODBUS_Base1 + MODBUS_len1)
    {
        ModbusError(ILLEGAL_DATA_ADDRESS);
        iLlegal_Function = 1;
        return;
    }
    
    MODBUS_RX[5] = 4;
    MODBUS_RX[7] = 0x01;
    MODBUS_RX[8] = 1; //Byte Count
    start = MODBUS_COMMAND.StartAddress.Val - MODBUS_Base1;
    len = MODBUS_COMMAND.NumberOfRegister.Val;
    
    for (i=0; i< len; i++)
    {
        if(IsSet(CurrentOutputState, start+i+4))
              SetBit(&code,i);
    }
    MODBUS_RX[9] = code; 
    memcpy(MODBUS_TX, MODBUS_RX, 10);
}

void WriteMultipleCoils()
{
     BYTE a,Contact_State;
     WORD i, Start;
    
    //Verify that the data can be sent
    if(MODBUS_COMMAND.StartAddress.Val < MODBUS_Base1 || MODBUS_COMMAND.StartAddress.Val >= MODBUS_Base1 + MODBUS_len1 || MODBUS_RX[12]> 1
    	|| MODBUS_COMMAND.StartAddress.Val + MODBUS_COMMAND.NumberOfRegister.Val > MODBUS_Base1 + MODBUS_len1)
    {
        ModbusError(ILLEGAL_DATA_ADDRESS);
        iLlegal_Function = 1;
        return;
    }
    
    MODBUS_RX[5] = 15;

    //Copy MODBUS_RX into MODBUS_TX and send MODBUS_TX as response
    memcpy(MODBUS_TX, MODBUS_RX, 12);
    a = MODBUS_COMMAND.NumberOfRegister.Val;  //Registers
    Start = MODBUS_COMMAND.StartAddress.Val - MODBUS_Base1;  //We just take the Starting Address Lo;
    
    for(i=0; i<a; i++)
    {
    	
    	Contact_State = IsSet(PreviousOutputState, Start+i+4);
      if (IsSet(MODBUS_RX[13],i) && Contact_State ==OFF)
      {
    	    SetBit(&CurrentOutputState,Start+i+4);
    	    bContactMethod[Start+i] = CONTACT_ON;
    	    ManualControl[Start+i] = TRUE;
    	    XEEWrite1BYTE(CONTACT_METHOD_ADDR + i + Start,  bContactMethod[i+Start]);	
      }	
      
      if (!IsSet(MODBUS_RX[13],i) && Contact_State ==ON)
      {
		      ClearBit(&CurrentOutputState,i+Start+4);
		      bContactMethod[i+Start] = CONTACT_OFF;
		      ManualControl[i+Start] = TRUE;
		      XEEWrite1BYTE(CONTACT_METHOD_ADDR + i + Start,  bContactMethod[i+Start]);	
      }
    }
}

void WriteSingleCoil()
{
    BYTE Start;
    BYTE Contact_State;

    //Verify that the data can be sent
    if(MODBUS_COMMAND.StartAddress.Val < MODBUS_Base1 || MODBUS_COMMAND.StartAddress.Val >= MODBUS_Base1 + MODBUS_len1)
    	// MODBUS_COMMAND.StartAddress.Val + MODBUS_COMMAND.NumberOfRegister.Val > MODBUS_Base1 + MODBUS_len1)
    {
        ModbusError(ILLEGAL_DATA_ADDRESS);
        iLlegal_Function = 1;
        return;
    }

    MODBUS_RX[5] = 5;
    //Copy MODBUS_RX into MODBUS_TX and send MODBUS_TX as response
    memcpy(MODBUS_TX, MODBUS_RX, 12);
    Start = MODBUS_COMMAND.StartAddress.Val - MODBUS_Base1;  //We just take the Starting Address Lo;
    Contact_State = IsSet(PreviousOutputState,Start+4);
        
    if (MODBUS_RX[10] == 0x00 &&  Contact_State == ON)
    {
		   //IsContactChanged = TRUE;
		   ClearBit(&CurrentOutputState,Start+4);
		   bContactMethod[Start] = CONTACT_OFF;
		   ManualControl[Start] = TRUE;
		   XEEWrite1BYTE(CONTACT_METHOD_ADDR + Start,  bContactMethod[Start]);
    }
    
    if (MODBUS_RX[10] == 0xff &&  Contact_State == OFF)
    {
    	 //IsContactChanged = TRUE;
    	 SetBit(&CurrentOutputState,Start+4);
    	 bContactMethod[Start] = CONTACT_ON;
    	 ManualControl[Start] = TRUE;
    	 XEEWrite1BYTE(CONTACT_METHOD_ADDR + Start,  bContactMethod[Start]);
    }
}

void ReadDiscreteInputs(void)     //input contact  state
{
    BYTE start,i,len;
    BYTE code = 0,realstate;

    //Verify that the data can be sent
    if(MODBUS_COMMAND.StartAddress.Val < MODBUS_Base || MODBUS_COMMAND.StartAddress.Val > MODBUS_Base + MODBUS_len ||
    	MODBUS_COMMAND.StartAddress.Val + MODBUS_COMMAND.NumberOfRegister.Val > MODBUS_Base + MODBUS_len)
    {
        ModbusError(ILLEGAL_DATA_ADDRESS);
        iLlegal_Function = 1;
        return;
    }
    
    if (MODBUS_COMMAND.NumberOfRegister.Val> MAX_INPUT_NUM)
    {
    		ModbusError(ILLEGAL_DATA_LEN);
    		iLlegal_Function = 1;
        return;
    }
    
    MODBUS_RX[5] = 4;
    MODBUS_RX[7] = 0x02;
    MODBUS_RX[8] = 1; //Byte Count	
    start = MODBUS_COMMAND.StartAddress.Val - MODBUS_Base;
    len = MODBUS_COMMAND.NumberOfRegister.Val;
    realstate = ~CurrentInputState;
    for (i=0; i< len; i++)
    {
        if(IsSet(realstate, start+i))
              SetBit(&code,i);
    }
    
    MODBUS_RX[9] = code; 
    memcpy(MODBUS_TX, MODBUS_RX, 10);	
}


/*****************************************************************************
  Function:
	void ReadHoldingRegister(void

  Summary:
        Implements read holding registers command. 

 *   Parameters:
	None

  Returns:
  	None
  ***************************************************************************/
//Reply with Holding register value
void ReadHoldingRegisters(void)
{
    BYTE i, Start,temp;

    //Verify that the data can be sent
    if(MODBUS_COMMAND.StartAddress.Val < MODBUS_Base2 || MODBUS_COMMAND.StartAddress.Val >= MODBUS_Base2 + MODBUS_len2 ||
    	 MODBUS_COMMAND.StartAddress.Val + MODBUS_COMMAND.NumberOfRegister.Val > MODBUS_Base2 + MODBUS_len2)
    {
        ModbusError(ILLEGAL_DATA_ADDRESS);
        iLlegal_Function = 1;
        return;
    }

    //Assemble the data to be sent
    
    //Function code
    MODBUS_RX[7] = 3;
    MODBUS_RX[8] = (char)MODBUS_COMMAND.NumberOfRegister.Val * 2;
    //Length
    MODBUS_RX[4] = 0;
    MODBUS_RX[5] = 3 + MODBUS_RX[8];

    //Copy MODBUS_RX and HOLdING_REG into MODBUS_TX and send MODBUS_TX as response
    memcpy(MODBUS_TX, MODBUS_RX, 9);
    Start = MODBUS_COMMAND.StartAddress.Val - MODBUS_Base2;
    for (i=0; i<MODBUS_COMMAND.NumberOfRegister.Val; i++)
    {
        if (bContactMethod[Start+i] == CONTACT_CTR_AUTO)
        	  temp = 2;
        else if (bContactMethod[Start+i] == CONTACT_CTR_ON)
        	  temp = 1;
        else if (bContactMethod[Start+i] == CONTACT_CTR_OFF)
        	  temp = 0;
        
        MODBUS_TX[10+2*i] = temp; 
        MODBUS_TX[9+2*i] = 0;	
    }
}

void WriteMultipleRegister(void)
{
    BYTE a,Contact_State;
    BYTE i, Start,temp;

    //Verify that the data can be sent
    if(MODBUS_COMMAND.StartAddress.Val < MODBUS_Base2 || MODBUS_COMMAND.StartAddress.Val >= MODBUS_Base2 + MODBUS_len2
    	 || MODBUS_COMMAND.StartAddress.Val + MODBUS_COMMAND.NumberOfRegister.Val > MODBUS_Base2 + MODBUS_len2)
    {
        ModbusError(ILLEGAL_DATA_ADDRESS);
        iLlegal_Function = 1;
        return;
    }

    MODBUS_RX[5] = 6;

    //Copy MODBUS_RX into MODBUS_TX and send MODBUS_TX as response
    memcpy(MODBUS_TX, MODBUS_RX, 12);
    a = MODBUS_COMMAND.NumberOfRegister.Val;  //Number of Registers
    Start = MODBUS_COMMAND.StartAddress.Val - MODBUS_Base2;  //We just take the Starting Address Lo;
    for(i=0; i<a; i++)
    {
         
         if (MODBUS_RX[14+i*2] == 0)
    	       temp = CONTACT_CTR_OFF;
         else if (MODBUS_RX[14+i*2] == 1) 
    	       temp = CONTACT_CTR_ON;
         else if (MODBUS_RX[14+i*2] == 2) 
    	       temp = CONTACT_CTR_AUTO;
    	   else 
    	   	{
    	   		 ModbusError(ILLEGAL_DATA_VALUE);
    	       iLlegal_Function = 1;
             return;	
    	   	}
    	   Contact_State = IsSet(PreviousOutputState, Start+i+4);
         if ((temp == CONTACT_CTR_OFF || temp == CONTACT_CTR_AUTO) &&  Contact_State ==ON)
         {
		        ClearBit(&CurrentOutputState,Start+i+4);
         }
         
         if (temp == CONTACT_CTR_ON  &&  Contact_State == OFF)
         {
         	 SetBit(&CurrentOutputState,Start+i+4);
	       }
	       bContactMethod[Start+i] = temp;
         XEEWrite1BYTE(CONTACT_METHOD_ADDR + Start+i, temp);
         ManualControl[i+Start] = TRUE;
    }
}


void WriteSingleRegister(void)
{
    BYTE Start;
    BYTE Contact_State,temp;

    //Verify that the data can be sent
    //Verify that the data can be sent
    if(MODBUS_COMMAND.StartAddress.Val < MODBUS_Base2 || MODBUS_COMMAND.StartAddress.Val >= MODBUS_Base2 + MODBUS_len2)
    	//|| MODBUS_COMMAND.StartAddress.Val + MODBUS_COMMAND.NumberOfRegister.Val > MODBUS_Base2 + MODBUS_len2)
    {
        ModbusError(ILLEGAL_DATA_ADDRESS);
        iLlegal_Function = 1;
        return;
    }

    MODBUS_RX[5] = 6;
    //Copy MODBUS_RX into MODBUS_TX and send MODBUS_TX as response
    memcpy(MODBUS_TX, MODBUS_RX, 12);
    Start = MODBUS_COMMAND.StartAddress.Val - MODBUS_Base2;  //We just take the Starting Address Lo;
    Contact_State = IsSet(PreviousOutputState,Start+4);
    // if ((val.byte == CONTACT_OFF || val.byte == CONTACT_AUTO) &&  Contact_State ==ON) 

    if (MODBUS_RX[11] == 0)
    	   temp = CONTACT_CTR_OFF;
    else if (MODBUS_RX[11] == 1) 
    	   temp = CONTACT_CTR_ON;
    else if (MODBUS_RX[11] == 2) 
    	   temp = CONTACT_CTR_AUTO;
    else 
    {
    	  ModbusError(ILLEGAL_DATA_VALUE);
    	  iLlegal_Function = 1;
        return;
    }
        
    if ((temp == CONTACT_CTR_OFF ||  temp == CONTACT_CTR_AUTO) && Contact_State ==ON)
    {
		    ClearBit(&CurrentOutputState,Start+4);
    }
    
    if (temp == CONTACT_CTR_ON  &&  Contact_State == OFF)
    {
    	  SetBit(&CurrentOutputState,Start+4);
    }
    bContactMethod[Start] = temp;
    XEEWrite1BYTE(CONTACT_METHOD_ADDR + Start,  temp);
    ManualControl[Start] = TRUE;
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

#endif //#if defined(STACK_USE_MODBUS_TCP_SERVER)

