/*********************************************************************
 *
 *  Berekely TCP client application.
 *  This application uses the BSD socket APIs and start a client
 *
 *********************************************************************
 * FileName:        BerkeleyTCPClient.c
 * Author               Date    	Comment
 *~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
 * Frank K Yang         8/15/13  	Original
 ********************************************************************/

#include "TCPIPConfig.h" 

#include "TCPIP_Stack/TCPIP.h"
#include "application.h"
#include "main.h"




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
    int           addrlen;
    static DWORD  ACKTimer = 0;
    static DWORD  KeepTalkingTimer = 0;
    int           len;
    char          recvBuffer[15];
    
    if (Receiver_IP[0].Val == 0x0000)
    {
      return;
    }
    switch(ClientSocket.SM)
    {
    
         case BSD_START:
            ClientSocket.ValidConnection = FALSE;
            addr.sin_addr.S_un.S_addr = Receiver_IP[0].Val;
            
            if((ClientSocket.Socket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP)) == INVALID_SOCKET )
            {
                return;
            }
         
            ClientSocket.SM = BSD_CONNECT;
            KeepTalkingTimer = TickGet();
            // no break;
    
        case BSD_CONNECT:
            addr.sin_port = SocketPort[0];
            addrlen = sizeof(struct sockaddr);
            
            if (ClientSocket.IsBuildConnection || !MACIsLinked()) 
            {
                    closesocket(ClientSocket.Socket);
                    ClientSocket.SM = BSD_START;
                    ClientSocket.IsBuildConnection = FALSE;
                    return;		
            } 
            
            if(connect( ClientSocket.Socket, (struct sockaddr*)&addr, addrlen) < 0)
            {
            	  if (TickGet() - KeepTalkingTimer > 5 * TICK_SECOND)  //every 30s talk to the peer to keep the connection.
            	  {
            	    closesocket(ClientSocket.Socket);
                    ClientSocket.SM = BSD_START;
           	    ClientSocket.ValidConnection = FALSE;
            	    KeepTalkingTimer = TickGet();
            	  }
          	  return;
            }
           // break;
    
        case BSD_SEND:
            if (ClientSocket.IsSendEvent2Slave)
            {
                ClientSocket.IsSendEvent2Slave = FALSE;
            }
            else 
            {
            	   if (TickGet() - KeepTalkingTimer < 15 * TICK_SECOND)  //every 30s talk to the peer to keep the connection.
            	   {
            	      break; 
            	   }
            }
            send(ClientSocket.Socket, (char*)TxBuffer, strlen((char*)TxBuffer)+1, 0);
            ACKTimer = TickGet();
            KeepTalkingTimer = TickGet();
            ClientSocket.SM = BSD_ACK;
            break;
            
        case BSD_ACK:
	          len = recv(ClientSocket.Socket, recvBuffer, sizeof(recvBuffer)-1, 0); //get the data from the recv queue
           
            if(len == 0)
            {
	         
	             if (TickGet() - ACKTimer >= 3 * TICK_SECOND)
	             {
                     ClientSocket.SM = BSD_CONNECT;
                     ClientSocket.ValidConnection = FALSE;
	             }
	         
	          }
	          else if (len < 0)
	          {
	          	   ClientSocket.SM = BSD_CONNECT;
                 ClientSocket.IsBuildConnection = TRUE;
                 ClientSocket.ValidConnection = FALSE;
	          	
	          }
            else if (len > 0)
            {
                    ClientSocket.SM = BSD_CONNECT;
                    ClientSocket.ValidConnection = TRUE;	
            }
            //ClientSocket.ValidConnection = TRUE;
           break;
      
        default:
            return;
    } //end switch
}

