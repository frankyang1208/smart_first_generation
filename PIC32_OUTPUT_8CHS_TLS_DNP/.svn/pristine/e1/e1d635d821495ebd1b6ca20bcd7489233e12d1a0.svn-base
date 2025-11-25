/*********************************************************************
 *
 *  Berekely TCP client application.
 *  This application uses the BSD socket APIs and start a client
 *
 *********************************************************************
 * FileName:        BerkeleyTCPClientDemo.c
 * Author               Date    	Comment
 *~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
 * Frank K Yang         8/15/13  	Original
 ********************************************************************/

#include "TCPIPConfig.h" 

#include "TCPIP_Stack/TCPIP.h"
#include "application.h"
#include "main.h"



// This is specific to this HTTP Client example
//static BYTE sendRequest[] = "GET /search?as_q=Microchip&as_sitesearch=microchip.com HTTP/1.0\r\nHost: www.google.com\r\nConnection: close\r\n\r\n";

/*********************************************************************
 * Function:        void BerkeleyTCPClient(void)
 *
 * PreCondition:    Stack is initialized()
 *
 * Input:           None
 *
 * Output:          None
 *
 * Side Effects:    None
 *
 * Overview:        None
 *
 * Note:            None
 ********************************************************************/
void BerkeleyTCPClient(void)
{
     static struct sockaddr_in addr;
    int addrlen;
    static DWORD ACKTimer = 0;
    static DWORD KeepTalkingTimer = 0;
    //static DWORD WaittoBuildSocketTimer = 0;
    //static BYTE CloseSocketDone = FALSE;
    int len;
    char recvBuffer[15];
    
    
             if (ReceiverIP.Val == 0x0000)
             {
               return;
             }
             switch(MasterSocket.SM)
             {
            
                  case BSD_START:
                     // Create a socket for this client to connect with 
                     
                     //if (bsdMasterSocket != INVALID_SOCKET)
                     //  return;
                       
                     MasterSocket.ValidConnection = FALSE;
                     
                     if (!IsSynEvent2Output)
                         return;
                     addr.sin_addr.S_un.S_addr = ReceiverIP.Val;
                     
                     if((MasterSocket.Socket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP)) == INVALID_SOCKET )
                     {
                         return;
                     }
                  
                     MasterSocket.SM = BSD_CONNECT;
                     KeepTalkingTimer = TickGet();
                     // no break;
            
                 case BSD_CONNECT:
                     addr.sin_port = SocketPort;
                     addrlen = sizeof(struct sockaddr);
                     
                     if (MasterSocket.IsBuildConnection || !IsSynEvent2Output || !MACIsLinked()) 
                     {
                             closesocket(MasterSocket.Socket);
                             MasterSocket.SM = BSD_START;
                             MasterSocket.IsBuildConnection = FALSE;
                             MasterSocket.ValidConnection = FALSE;
                             return;		
                     } 
                     
                     if(connect( MasterSocket.Socket, (struct sockaddr*)&addr, addrlen) < 0)
                     {
                     	  if (TickGet() - KeepTalkingTimer > 5 * TICK_SECOND)  //every 30s talk to the peer to keep the connection.
                     	  {
                     	    closesocket(MasterSocket.Socket);
                            MasterSocket.SM = BSD_START;
                    	    MasterSocket.ValidConnection = FALSE;
                     	    KeepTalkingTimer = TickGet();
                     	  }
                   	  return;
                     }
                    // break;
            
                 case BSD_SEND:
                     //send TCP data
                    
                     if (MasterSocket.IsSendEvent2Slave)
                     {
                     	 MasterSocket.IsSendEvent2Slave = FALSE;
                     }
                     else 
                     {
                    	if (TickGet() - KeepTalkingTimer < 15 * TICK_SECOND)  //every 15s talk to the peer to keep the connection.
                     	{
                     	   break; 
                     	}
                     }
                    //debug
                    //  if  (MasterSocket.IsSendEvent2Slave)
                    //  {
                        send(MasterSocket.Socket, (char*)SocketBuffer, 10, 0);
                    //    MasterSocket.IsSendEvent2Slave = FALSE;
                    //  }
                     
                     ACKTimer = TickGet();
                     KeepTalkingTimer = ACKTimer;
                     MasterSocket.SM = BSD_ACK;
                    //  MasterSocket.IsSendEvent2Slave = FALSE;
                     break;
                     
                 case BSD_ACK:
                         
	                 len = recv(MasterSocket.Socket, recvBuffer, sizeof(recvBuffer)-1, 0); //get the data from the recv queue
	                 /***
	                 if (MasterSocket.IsSendEvent2Slave)
                         {
                            MasterSocket.SM = BSD_CONNECT;
                            break;
                         }
                         ***/
                         if(len == 0)
                         {
	         	    
	         	    if (TickGet() - ACKTimer >= 2 * TICK_SECOND)
	         	    {
                                 
                                 StackInit(TRUE);
                                 InitBerkeleySocket();
	         	    }
	         	    
	         	}
	         	else if (len < 0)
	         	{
	         		 MasterSocket.SM = BSD_CONNECT;
                                 MasterSocket.IsBuildConnection = TRUE;
                                 MasterSocket.ValidConnection = FALSE;
                                 MasterSocket.IsSendEvent2Slave = FALSE;
                                
	         		
	         	}
                         else if (len > 0)
                         {
                                 MasterSocket.SM = BSD_CONNECT;
                                 MasterSocket.ValidConnection = TRUE;
                                	
                         }
                        
                       break;
                 
                 
                 default:
                     return;
             } //end switch
}

