/*********************************************************************
 *
 *  Generic TCP Client
 *  Module for Microchip TCP/IP Stack
 *   -Implements an example HTTP client and should be used as a basis 
 *	  for creating new TCP client applications
 *	 -Reference: None.  Hopefully AN833 in the future.
 *
 *********************************************************************
 * FileName:        GenericTCPClient.c
 * Author               Date    Comment
 *~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
 * Frank K Yang
 ********************************************************************/
#define __GENERICTCPCLIENT_C

#include "TCPIPConfig.h"

#include "TCPIP Stack/TCPIP.h"

#include "application.h"

#include "main.h"



/*****************************************************************************
  Function:
	void GenericTCPClient(void)

  Summary:
	Implements a simple HTTP client (over TCP).

  Description:
	This function implements a simple HTTP client, which operates over TCP.  
	The function is called periodically by the stack, and waits for BUTTON1 
	to be pressed.  When the button is pressed, the application opens a TCP
	connection to an Internet search engine, performs a search for the word
	"Microchip" on "microchip.com", and prints the resulting HTML page to
	the UART.
	
	This example can be used as a model for many TCP and HTTP client
	applications.

  Precondition:
	TCP is initialized.

  Parameters:
	None

  Returns:
  	None
  ***************************************************************************/
void GenericTCPClient(void)
{

	static TCP_SOCKET	MySocket[3] = {INVALID_SOCKET};
	

	static DWORD ACKTimer[3] = {0};
        static DWORD KeepTalkingTimer[3] = {0};
        
        int length;
        
        BYTE i;
	
	static enum _GenericTCPState
	{
		SM_HOME = 0,
		SM_SEND,
		SM_ACK
	} GenericTCPState[3] = {SM_HOME};
	
	char recvBuffer[15];
//	BYTE ReceiverString[] ={0xc0, 0x2e, 0xa8, 0x2e, 0x01, 0x2e, 0x98};

	
	SOCKET_INFO *remoteSockInfo;
        
	for (i=0; i<3; i++)
	{
	        
	        if (ReceiverIP[i].Val == 0x0000)
	        {
	              continue;	
	        }
	        switch(GenericTCPState[i])
	        {
	        	case SM_HOME:
	        		// Connect a socket to the remote TCP server
	        		MasterSocket[i].ValidConnection = FALSE;
	        		
	        		//#define PTR_BASE  unsigned short,   Base RAM and ROM pointer types for given architecture
	        		MySocket[i] = TCPOpen((PTR_BASE)&ReceiverIP[i].Val, TCP_OPEN_IP_ADDRESS, SocketPort[i], TCP_PURPOSE_CONTACT);
	        		
	        		// Abort operation if no TCP socket of type TCP_PURPOSE_GENERIC_TCP_CLIENT is available
	        		// If this ever happens, you need to go add one to TCPIPConfig.h
	        		if(MySocket[i] == INVALID_SOCKET)
	        		{
	        			break;
	        		}
                                 
                                
	        		GenericTCPState[i]++;
	        		KeepTalkingTimer[i] = TickGet();
	        		break;
                
	        	case SM_SEND:
	        	        if (MasterSocket[i].IsBuildConnection  ||  (!MACIsLinked())) 
                                {
                                     TCPDisconnect(MySocket[i]);
	        		     MySocket[i] = INVALID_SOCKET;
                                     GenericTCPState[i] = SM_HOME;
                                     MasterSocket[i].IsBuildConnection = FALSE;
                                     break;		
                                } 
                                
	        	
	        		// Wait for the remote server to accept our connection request
	        		if(!TCPIsConnected(MySocket[i]))
	        		{
	        			// Time out if too much time is spent in this state
	        			if(TickGet() - KeepTalkingTimer[i] > 5 * TICK_SECOND)
	        			{
	        				// Close the socket so it can be used by other modules
	        				TCPDisconnect(MySocket[i]);
	        				MySocket[i] = INVALID_SOCKET;
                                                GenericTCPState[i] = SM_HOME;
                                                break;
	        				      
	        			}
	        			break;
	        		}
                
	        		
	        		
	        		if (MasterSocket[i].IsSendEvent2Slave)
                                {
                                    MasterSocket[i].IsSendEvent2Slave = FALSE;
                                }
                                else 
                                {
                                	if (TickGet() - KeepTalkingTimer[i] < 15 * TICK_SECOND)  //every 30s talk to the peer to keep the connection.
                                	{
                                	   break; 
                                	}
                                }
	        		
	        		KeepTalkingTimer[i] = TickGet();
	        		
	        		if(TCPIsPutReady(MySocket[i]) < 15u)
	        			break;
	        		TCPPutString(MySocket[i], SocketBuffer);
	        		TCPFlush(MySocket[i]);
	        		
	        		//GenericTCPState[i] = SM_ACK;
	        	        ACKTimer[i] = TickGet();
	        		break;
	        		
                        case SM_ACK:
                                
                        
                                if(!TCPIsConnected(MySocket[i]))
	        		{
	        			TCPDisconnect(MySocket[i]);
	        			MySocket[i] = INVALID_SOCKET;
                                        GenericTCPState[i] = SM_HOME;
	        			break;
	        		}
                        
                                length = TCPGetArray(MySocket[i], (BYTE*)recvBuffer, 10);
                                
                                remoteSockInfo = TCPGetRemoteInfo(MySocket[i]);
                                
                                if(length == 0 || remoteSockInfo->remote.IPAddr.Val != ReceiverIP[i].Val)
                                {
	        	            if (TickGet() - ACKTimer[i] >= 2 * TICK_SECOND)
	        	            {
                                        TCPDisconnect(MySocket[i]);
	        			MySocket[i] = INVALID_SOCKET;
                                        GenericTCPState[i] = SM_HOME;
	        			break;
	        	            }
	        	        }
                                
                                else if(length < 0) //error condition
                                {
                                    TCPDisconnect(MySocket[i]);
	        		    MySocket[i] = INVALID_SOCKET;
                                    GenericTCPState[i] = SM_HOME;
                                    break;
                                }
                                else if (length > 0)
                                {
                                   GenericTCPState[i] = SM_SEND;
                                   MasterSocket[i].ValidConnection = TRUE;	
                                   break;	
                                }
                                break;
                
	        }  //end switch
   }    //end for (i=0; i<3; i++)
} 


