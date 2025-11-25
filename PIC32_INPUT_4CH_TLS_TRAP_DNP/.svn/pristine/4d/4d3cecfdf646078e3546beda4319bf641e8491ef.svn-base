/*********************************************************************
 *
 *   DNPv300 Over TCP/IP For RLH Smart Device Platform
 *   
 *********************************************************************
 * FileName:        dnpv3.c
 * Dependencies:    dnpv3.h, TCP/IP Stack
 * Processor:       PIC32 etc Bit32
 * Compiler:        Microchip C30 v3.36 or higher
 * Company:         RLH Indursties, Inc.
 *
 * Comment:         Entry Function  DNPv3_Task()
 *
 * Author               Date                   Comment
 *~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
 * Frank K. Yang	10/1/2016 	        Initial     
 ********************************************************************/
  
#define __DNPV3_C

#include "TCPIP_Stack/TCPIP.h"  
//#include <wolfssl/ssl.h>         
//#include <wolfssl/wolfcrypt/error-crypt.h>
//#include <wolfssl/internal.h>
#if defined(STACK_USE_DNPV3) 
#include "application.h"


#define DNPv3_QUERY_INTERVAL		(1 * 60ull* 60ull * TICK_SECOND)
#define YK_STATUS                       (data[10])


extern void  WriteUTC2RTC(void); ///This function is in SNTP.c
extern void  ConfigFactoryDefault(void);  //This function is in CustomHTTPApp.c
//extern int   SocketReceive(WOLFSSL* ssl, char *buf, int sz,  int sock); //in SMTP.c
//extern int   SocketSend(WOLFSSL* ssl, char *buf, int sz,  int sock);    //in SMTP.c
extern void  LocalTime2UTC(rtccTime* pTm, rtccDate* pDt, QWORD *r);
extern DWORD CLOCK;  //in main.c
extern DWORD dwSNTPSeconds;

/*************************************************************************************/
//  Function:
//    BYTE GetFuncByte(BYTE ctrl)
//
//  Description:
//     none
//
//  Remarks:
//    None
/*************************************************************************************/
BYTE GetFuncByte(BYTE ctrl) 
{
   return ctrl &  MASK_FUNC;
}

/*************************************************************************************/
//  Function:
//    BOOL IsFromMaster(BYTE ctrl) 
//
//  Description:
//     none
//
//  Remarks:
//    None
/*************************************************************************************/
BOOL IsFromMaster(BYTE ctrl) 
{
    return (ctrl & MASK_DIR) != 0;
}

/*************************************************************************************/
//  Function:
//    BOOL IsPriToSec(BYTE ctrl) 
//
//  Description:
//     none
//
//  Remarks:
//    None
/*************************************************************************************/
BOOL IsPriToSec(BYTE ctrl)
{
    return (ctrl & MASK_PRM) != 0;
}

/*************************************************************************************/
//  Function:
//    BOOL IsFcbSet(BYTE ctrl) 
//
//  Description:
//     none
//
//  Remarks:
//    None
/*************************************************************************************/
BOOL IsFcbSet(BYTE ctrl) 
{
    return (ctrl & MASK_FCB) != 0;
}

/*************************************************************************************/
//  Function:
//    BOOL IsFcvDfcSet(BYTE ctrl) 
//
//  Description:
//     none
//
//  Remarks:
//    None
/*************************************************************************************/	
BOOL IsFcvDfcSet(BYTE ctrl)
{
    return (ctrl & MASK_FCV) != 0;
}

/*************************************************************************************/
//  Function:
//    BOOL ValidLength(BYTE aLength)
//
//  Description:
//     none
//
//  Remarks:
//    None
/*************************************************************************************/
BOOL ValidLength(BYTE aLength) 
{
	return aLength > 4;
}

/*************************************************************************************/
//  Function:
//    void DNP_Init(void)
//
//  Description:
//     Initialize the structure of gloable variable pdnp which controls the whole DNPv3 stack
//
//  Remarks:
//    None
/*************************************************************************************/
BOOL DNPv3_Init(void)  
{  
      BYTE i; 
        pdnp.DIR = 0;
        pdnp.SrcAddr  = dnpCtr.sadr;
        pdnp.DesAddr  = dnpCtr.dadr;
        pdnp.L_SendBuf = NULL;
        pdnp.L_SendLen = 0;
        pdnp.L_SendFcb = 0;   
        pdnp.L_RecvFcb = 0;   
        pdnp.L_SendDfc = 0;   
        pdnp.L_RecvDfc = 0;   
        pdnp.L_Status  = LST_OFFLINE;    
        //pdnp.L_DelayWait=0;
        pdnp.L_ReSendCnt = 0;
        pdnp.T_RecvSeq = 0; 
        pdnp.T_SendSeq = 0;
        pdnp.A_RecvBufST = AST_EMPTY;
        pdnp.A_SendBufST = AST_EMPTY;
        pdnp.A_SendSeq1 = 0;
        pdnp.A_SendSeq2 = 0;
        pdnp.A_RecvSeq1 = 0;
        pdnp.A_RecvSeq2 = 0;
        pdnp.A_Solicited = 0;
        //pdnp.A_Cnt = 0;
        pdnp.A_DelayCon = 0;
        pdnp.A_YKBuf = NULL;
        pdnp.A_YKLen = 0;   
        pdnp.APDURecvPos = 0;
        pdnp.APDUSendPos = 0;
        pdnp.APDURecvBuf = NULL;
        pdnp.APDURecvLen = 0;
        pdnp.APDUSendBuf = NULL;
        pdnp.APDUSendLen = 0;
        pdnp.ASDUFilled = 0;
        pdnp.ASDUFunc = AP_RESPONSE_CODE;
        pdnp.ASDUBuf = NULL;
        pdnp.ASDULen = 0;
        pdnp.ASDUPos = 0;
        pdnp.A_IInWord = IIN_DEVICE_RESTART;   
        pdnp.isResponse = FALSE;
        
        gmRunPort.bufpos = 0;
        gmRunPort.buflen = 0;
        
        pdnp.L_SendBuf = (BYTE *)(malloc((size_t)DNP_LINK_LAYER_LEN));
           
        if (pdnp.L_SendBuf==NULL)
            return 0;
        
        pdnp.APDUSendBuf = (BYTE *)(malloc((size_t)DNP_APDU_LEN));
        if (pdnp.APDUSendBuf==NULL)
            return 0;
            
        pdnp.APDURecvBuf = (BYTE *)(malloc((size_t)DNP_APDU_LEN));
        
        if (pdnp.APDURecvBuf==NULL)
            return 0;
            
        pdnp.ASDUBuf = (BYTE *)(malloc((size_t)DNP_ASDU_LEN));
        
        if (pdnp.ASDUBuf==NULL)
            return 0;
            
        pdnp.A_YKBuf = (BYTE *)(malloc((size_t)80));
        
        if (pdnp.A_YKBuf==NULL)
            return 0;
        
        InitCrcTable(mpCrcTable, 0xA6BC);
        
//        for(i=0; i<MAX_OUTPUT_NUM; i++)
//        {
//            YKCtr[i].rear   = 0;
//            YKCtr[i].front  = 0;
//            YKCtr[i].size   = 0;
//            YKCtr[i].sm     = SM_YK_HOME;
//        }    
        return 1;
} 

/*************************************************************************************/
//  Function:
//    void DNPv3FreeDynAllocMem(void)
//
//  Description:
//     Free memory which DNPv3 stack took.
//
//  Remarks:
//    None
/*************************************************************************************/
void DNPv3FreeDynAllocMem(void)
{
	
    //if (gmRunPort.bufdata != NULL)
    //{
    //    free(gmRunPort.bufdata);
    //    gmRunPort.bufdata = NULL;
        gmRunPort.buflen = 0;
        gmRunPort.bufpos = 0;
    //}
    	
    if (pdnp.L_SendBuf!=NULL)
    {
    	free(pdnp.L_SendBuf);
        pdnp.L_SendBuf = NULL;
        pdnp.L_SendLen = 0;
    }
    
    if (pdnp.APDUSendBuf != NULL)
    {
    	free(pdnp.APDUSendBuf);
    	pdnp.APDUSendBuf = NULL;
    	pdnp.APDUSendLen = 0;
    }
    
    if (pdnp.APDURecvBuf!=NULL)
    {
    	free(pdnp.APDURecvBuf);
    	pdnp.APDURecvBuf = NULL;
    	pdnp.APDURecvLen = 0;
    }
    
    if (pdnp.ASDUBuf!=NULL)
    {
    	free(pdnp.ASDUBuf);
    	pdnp.ASDUBuf = NULL;
    	pdnp.ASDULen = 0;
    }
    
    if (pdnp.A_YKBuf != NULL)
    {
    	free(pdnp.A_YKBuf);
    	pdnp.A_YKBuf = NULL ;
    }
}

/*************************************************************************************/
//  Function:
//    void DNP_ReSendLink(void)
//
//  Description:
//     re-send the data which is in the My_DNP_bufptr.L_SendBuf
//
//  Remarks:
//    None
/*************************************************************************************/
void DNP_ReSendLink(void)  
{  
    
     if(pdnp.L_SendLen >= 10) 
     {
         Write_DNPv3_ETH(pdnp.L_SendBuf, pdnp.L_SendLen); 
     }
}  



/*************************************************************************************/
//  Function:
//    int DNP_LinkSend(BYTE dlFunc,BYTE dlPrm,BYTE *trdata,size_t trlen)  
//
//  Description:
//     Building Data Link layer frame and send it out  DNP?????? 
//
//  Parameters: 
//        dlFunc -- Data Link Layer Function
//        dlPrm  -- Data Link Layer Primary/Secondary
//        trdata -- pointer to transport layer data
//        trlen  -- the length of transport layer data
//  Remarks:
//    None
/*************************************************************************************/
int DNP_LinkSend(BYTE dlFunc, BYTE dlPrm, BYTE *trdata, size_t trlen)  
{  
    BYTE     wait_ack=0;  

    DNP_LPDU lpdu;  
    
    BYTE     *Res,*Des;
    
    WORD     i, block, resbytes, crc; 
    
    size_t   Len=0;
    
    lpdu.h05 = DNP_SYSNC1;    //0x05  
    lpdu.h64 = DNP_SYSNC2;    //0x64
    
    if(pdnp.DIR==0 && dlFunc==FUNC_USER_DATA)
    { 
         dlFunc = FUNC_UNACK_DATA; //HARRIS ??????? 
    }
     
    lpdu.hctrl  = (pdnp.DIR?bDIR:0x00)|(dlPrm?bPRM:0x00)|dlFunc; 
     
    lpdu.hdes_l = dnpCtr.dadr & 0xff;  
      
    lpdu.hdes_h = (dnpCtr.dadr>>8) & 0xff; 
       
    lpdu.hsrc_l = dnpCtr.sadr & 0xff; 
      
    lpdu.hsrc_h = (dnpCtr.sadr>>8) & 0xff; 
     
    if(dlPrm)  
    {     
        if(dlFunc==FUNC_RESET_DL || dlFunc==FUNC_RESET_APP)  
        {
                wait_ack = 1;  
        }
        else if(dlFunc==FUNC_TST_DLST || dlFunc==FUNC_USER_DATA)  
        {  
        	wait_ack = 1;  
                lpdu.hctrl |= bFCV | (pdnp.L_SendFcb?bFCB:0x00);  
        }  
    }   
    else  
    {     
        lpdu.hctrl |= (pdnp.L_SendDfc? bDFC:0x00);  
    }  
    if(trdata!=NULL && trlen>0 && trlen <= DNP_TRAN_LAYER_LEN)//?????????  
    {
         lpdu.hlen = 5 + trlen;  
    }
    else  //No application data
    { 
    	  lpdu.hlen=5; 
    	  trlen=0;   
    }   
      
   //??CRC?  
    Res = trdata;  
    Des = (BYTE*)&lpdu;  
      
    AddCRC(&Des[Len],8);
    
    Len += 10; 
       
    if(trlen>0)  
    {  
        block = trlen / 16;  
        resbytes = trlen % 16;  
        for(i=0; i<block; i++)  
        { 
             memmove(&Des[Len], Res, 16);
             AddCRC(&Des[Len],16);  
              
             Len += 18;   
             Res += 16;  
        }  
        if(resbytes)  
        { 
             memmove(&Des[Len],Res,resbytes); 
             AddCRC(&Des[Len],resbytes); 
              
             Len += resbytes;
             Len +=2;  
        }  
    }  
    if(wait_ack) 
    { 
         memmove(pdnp.L_SendBuf, Des, Len);  
         pdnp.L_SendLen = Len;  
         pdnp.L_Status  = LST_WAIT;
         pdnp.L_WaitClock =  CLOCK;   
    }  
      
    Write_DNPv3_ETH(Des, Len);    
    return Len;      
}

/*************************************************************************************/
//  Function:
//    WORD DNP_GetIIns(void)
//
//  Description:
//     Get Internal Indications
//  Remarks:
//     none
/*************************************************************************************/
WORD DNP_GetIIns(void)  
{     
   
     if(dnpCtr.class60_ready && !dnpCtr.en_unsol)
     {
            pdnp.A_IInWord |= IIN_CLASS1_EVENTS; 
            dnpCtr.class60_ready = FALSE;   // set "TRUE" in main.c "DNPv3ReportIOStatus()" 
           //pdnp.A_IInWord &= ~IIN_CLASS1_EVENTS;
     }
     else      
            pdnp.A_IInWord &= ~IIN_CLASS1_EVENTS;  
       
    if(dnpCtr.localControl)
          pdnp.A_IInWord |= IIN_LOCAL_CONTROL;  
    else  
          pdnp.A_IInWord &= ~IIN_LOCAL_CONTROL;  
    
    return pdnp.A_IInWord; 
}


/*************************************************************************************/
//  Function:
//    int DNP_Fill_APDU(BYTE aFir,BYTE aFin,BYTE aFunc,BYTE *pAsdu, WORD Len)
//
//  Description:
//     Building the Application layer header 
//
//  Parameters: 
//        aFir  -- Is the first fragment of a complete application message?(1: Yes; 0:No)
//        aFin  -- Is the final fragment of a complete application message?(1: Yes; 0:No)
//        aFun  -- Application layer Function
//        pAsdu -- Application data
//        Len   -- Application data length
//  Remarks:
//    None
/*************************************************************************************/  
int DNP_Fill_APDU(BYTE aFir, BYTE aFin, BYTE aFunc, BYTE *pAsdu, WORD Len)  
{   

  DNP_ALAYER   *papp;  
  size_t        aLen=0;  
  
  
  if(pdnp.A_SendBufST != AST_DONE && pdnp.A_SendBufST != AST_EMPTY )
       return 0; 
        
  papp = (DNP_ALAYER *)&pdnp.APDUSendBuf[0]; 
  
  //papp = (DNP_ALAYER *)pdnp.APDUSendBuf; 
   
  papp->AC = 0; 
   
       
  //aFunc=AP_UNSOLICITED_CODE   130
  
  if(aFunc == AP_UNSOLICITED_CODE)  
  {    
      if(aFir)    
      {   
      	  pdnp.A_SendSeq2 = 16;  
          papp->AC |= aFIR;    
      }   
      if(aFin) 
      {
          papp->AC |=aFIN;    
      }
      papp->AC |= pdnp.A_SendSeq2;  
      papp->AC |= aCON;                 //need confirm
      pdnp.A_SendSeq2 = (pdnp.A_SendSeq2 + 1) % 16 + 16;  
  }  
  else   
  {  
     if(aFir)    
      {   
      	  pdnp.A_SendSeq1 = 0;  
          papp->AC |= aFIR;    
      }   
      if(aFin) 
           papp->AC |= aFIN;    
        
      if(pdnp.DIR == 0)
           papp->AC |= pdnp.A_RecvSeq1;     
      else  
           papp->AC |= pdnp.A_SendSeq1; 
            
      pdnp.A_SendSeq1 = (pdnp.A_SendSeq1 + 1) % 16;  
  } 
   
  papp->FC = aFunc;  
    
  aLen = 2;
    
  if(pdnp.DIR == 0)   //This is from outstation
  {   
         DNP_GetIIns();  
         papp->aData[0] = pdnp.A_IInWord & 0xff;  
         papp->aData[1] = (pdnp.A_IInWord>>8) & 0xff;  
         aLen += 2;   
  } 
   
  pdnp.APDUSendLen = aLen; 
   
  if(pAsdu!=NULL && Len>0)  //Application Data
  {
      memmove(&pdnp.APDUSendBuf[aLen], pAsdu, Len);  
      pdnp.APDUSendLen += Len;  
  }  
  pdnp.APDUSendPos = 0;  
  pdnp.A_SendBufST = AST_READY;  
  return 1;  
}  


/*************************************************************************************/
//  Function:
//    void  DNP_aSend(void)
//
//  Description:
//       
//  Remarks:
//    None
/*************************************************************************************/ 
void DNP_aSend(void)   
{     
     
  DNP_ALAYER  *papp;
  //DNP_TLAYER  trdata;
  size_t      datalen = 0;  
  BYTE        aFir,aFin; 
  
  papp = (DNP_ALAYER *)pdnp.APDUSendBuf;
  
  if(pdnp.A_SendBufST == AST_WAITACK)  
  {   
        pdnp.A_DelayCon++;   
        if(pdnp.A_DelayCon < ATI_DELAYCON)   
             return ; 
        //????  
        pdnp.A_DelayCon = 0;   
        pdnp.APDUSendPos = 0;  
        pdnp.A_SendBufST = AST_READY;  
  }  
  pdnp.A_DelayCon = 0;  
  
  if(pdnp.A_SendBufST==AST_EMPTY || pdnp.A_SendBufST==AST_DONE )  
  {    
         
       if(pdnp.ASDUFilled && pdnp.ASDULen>0 && pdnp.ASDUPos< pdnp.ASDULen)  
       {     
       	     aFir = 0;
       	     aFin = 0;  
             if(pdnp.ASDUPos==0)   
                  aFir = 1;
                  
             datalen = pdnp.ASDULen - pdnp.ASDUPos;  
             datalen = MIN(datalen, DNP_APDU_LEN - 4);
                
             if(pdnp.ASDUPos+datalen >= pdnp.ASDULen)  
             { 
             	   aFin = 1;  
             }  
             if(DNP_Fill_APDU(aFir,aFin,pdnp.ASDUFunc, &pdnp.ASDUBuf[pdnp.ASDUPos],datalen))  
             { 
             	   pdnp.ASDUPos += datalen;  
                   pdnp.A_SendBufST = AST_READY;  
             }  
             if(pdnp.ASDUPos >= pdnp.ASDULen)  
             { 
                   pdnp.ASDUPos = 0;  
                   pdnp.ASDULen = 0;  
                   pdnp.ASDUFilled = 0;    
             }  
        }  
  }  
       
  if(pdnp.APDUSendLen==0                   || 
     pdnp.APDUSendPos >= pdnp.APDUSendLen ||   
     (pdnp.A_SendBufST!=AST_READY && pdnp.A_SendBufST!=AST_DOING)
    )  
   {  
         return ;  
   }  
    
  if(pdnp.APDUSendPos==0)  
  {  
         pdnp.T_SendSeq=0;  
         tx_trdata.TH |=tFIR;  
  } 
   
  datalen = pdnp.APDUSendLen - pdnp.APDUSendPos; 
  datalen = MIN(datalen, DNP_TRAN_LAYER_LEN-1); //no TH   
  
  memmove(tx_trdata.tData, &pdnp.APDUSendBuf[pdnp.APDUSendPos], datalen);  
  pdnp.APDUSendPos += datalen;  
  datalen++;  //TH  
    
  if(pdnp.APDUSendPos >= pdnp.APDUSendLen) 
  {  
          tx_trdata.TH |= tFIN;  
          if(APCON(papp->AC)) //need confirm 
          {
           	pdnp.A_SendBufST = AST_WAITACK; 
                pdnp.APDUSendPos = 0;  
          }   
          else  
          { 
           	pdnp.A_SendBufST = AST_DONE;      
                pdnp.APDUSendPos = 0;   
          }  
  } 
   
  tx_trdata.TH |= pdnp.T_SendSeq; 

  pdnp.T_SendSeq = (pdnp.T_SendSeq + 1) % 64;  
  
  DNP_LinkSend(FUNC_USER_DATA, PRIMARY, (BYTE*)&tx_trdata, datalen);  
} 

/*************************************************************************************/
//  Function:
//    void DNP_Respond_APCI(void)
//
//  Description:
//    
//  Remarks:
//    None
/*************************************************************************************/
void DNP_Respond_APCI(void)  
{  
    if(DNP_Fill_APDU(FIR_FIRST_FRAGMENT, FIN_LAST_FRAGMENT, AP_RESPONSE_CODE, NULL, 0))
    {  
       DNP_aSend(); 
    }
}  

/*************************************************************************************/
//  Function:
//    void DNP_Confirm_APCI(void)
//
//  Description:
//    
//  Remarks:
//    None
/*************************************************************************************/
void DNP_Confirm_APCI(void)  
{  
    if(DNP_Fill_APDU(FIR_FIRST_FRAGMENT, FIN_LAST_FRAGMENT, AP_CONFIRM_CODE, NULL, 0)) 
    { 
       DNP_aSend();  
    }
}  


/*************************************************************************************/
//  Function:
//    void DNP_ACK(void)
//
//  Description:
//    This routine fill FC_SEC_ACK as SECONDARY to link layer, and send it out.
//    //??????
//  Precondition:
//     None
/*************************************************************************************/
void DNP_ACK(void)  
{  
     DNP_LinkSend(FC_SEC_ACK, SECONDARY,NULL,0);    
} 


/*************************************************************************************/
//  Function:
//    void DNP_NACK(void)
//
//  Description:
//    This routine fill FC_SEC_NACK as SECONDARY to link layer, and send it out.
//    //?????????
//  Precondition:
//     None
//
/*************************************************************************************/
void DNP_NACK(void)  
{  
     DNP_LinkSend(FC_SEC_NACK, SECONDARY,NULL,0);    
}  


/*************************************************************************************/
//  Function:
//    void DNP_Respond_LST(void)
//
//  Description:
//    This routine fill FC_SEC_LINK_STATUS as SECONDARY to link layer, and send it out.
//    //??????
//  Precondition:
//     None
//
/*************************************************************************************/
void DNP_Respond_LST(void)  
{  
     DNP_LinkSend(FC_SEC_LINK_STATUS, SECONDARY, NULL,0);  
} 
 

/*************************************************************************************/
//  Function:
//    void DNP_ResetDlk(void)  
//
//  Description:
//    This routine fill FUNC_RESET_DL as SECONDARY to link layer, and send it out, Meanwhile reset the
//    My_DNP_bufptr struct.
//    //?????? 
//  Precondition:
//     None
/*************************************************************************************/    
void DNP_ResetDlk(void)  
{  

  pdnp.L_SendFcb = 1;  
  pdnp.L_RecvFcb = 0;  
  pdnp.L_SendDfc = 0;  
  pdnp.L_RecvDfc = 0;  
    
  DNP_LinkSend(FUNC_RESET_DL, PRIMARY, NULL,0);    
    
}  

/*************************************************************************************/
//  Function:
//    void DNP_AckReset(void)   
//
//  Description:
//    This routine fill FUNC_RESET_DL as SECONDARY to link layer, and send it out, Meanwhile reset the
//    My_DNP_bufptr struct.
//    //?????? 
//  Precondition:
//     None
/*************************************************************************************/      
void DNP_AckReset(void)  
{  
    
   pdnp.L_SendFcb=1;  
   pdnp.L_RecvFcb=0;  
   pdnp.L_RecvDfc=0;  
     
   DNP_ACK();   
}



/*************************************************************************************/
//  Function:
//    void DNP_RTU_PROCESS_DLINKPacket(DNP_LPDU *lpdu,int datalen)     
//
//  Description:
//      DNP RTU Process incoming data link layer data 
//
//  Parameters:
//      lpdu    -- pointer to Linker layer data
//      datalen -- length of the linker data
//  Remarks:
//      none
/*************************************************************************************/  
void DNP_RTU_PROCESS_DLINKPacket(DNP_LPDU *lpdu, int datalen)  
{  
     //DNP_TLAYER  trdata;  
     int      trlen; 
       
     BYTE   Func;
     BYTE   Fcb; 
     BYTE   Dfc;  
     
     Func = GetFuncByte(lpdu->hctrl);
       
     Fcb  = IsFcbSet(lpdu->hctrl);  //The frame count bit
     
     Dfc  = IsFcvDfcSet(lpdu->hctrl);   //Data flow control bit
     
     if (!IsCorrectCRC(gmRunPort.bufdata, 8))  //gmRunPort is gloable variable
         return;
     
     if (!ValidLength(lpdu->hlen))  //if the message length is less than 5
         return;
        
     if(lpdu->hsrc_l + lpdu->hsrc_h*256 != dnpCtr.dadr)  //check Link layer address
         return;   
       
     if(!IsFromMaster(lpdu->hctrl))
         return; 
          
     if(!IsPriToSec(lpdu->hctrl))  //From outstation confirm/response;   PRM = 0 frame from secondary (responding station)              
     {     
         if(Func == FC_SEC_ACK  && !Dfc)      //Data flow control(Dfc) bit
         {  
         	//The frame count bit(FCB) toggles for each successful SEND-CONFIRM service
         	pdnp.L_SendFcb = !pdnp.L_SendFcb;   
                pdnp.L_Status  = LST_ONLINE;   
         }              
         else if(Func == FC_SEC_LINK_STATUS && !Dfc)
         {
                 pdnp.L_Status  = LST_ONLINE;  
         }
         else if(Func == FC_SEC_NACK)    
         {  
                 DNP_ResetDlk();  //Reset link 
         }  
         else  
         {     
                 pdnp.L_Status = LST_BUSY; //????(?)    
         }
             
     }  
     else     //???  primary -->secondary;   PRM = 1: frame from primary(initiating station)  
     {     
         if(Dfc && (Func==FC_PRI_TEST_LINK_STATES || Func==FC_PRI_CONFIRMED_USER_DATA))  
         {   //Test FCV
                pdnp.L_RecvFcb = !pdnp.L_RecvFcb;//!Fcb; The frame count bit(FCB) toggles for each successful SEND-CONFIRM service   
                if(Fcb != pdnp.L_RecvFcb)  
                {   
                    DNP_NACK();  
                    return ;  
                }  
         }  
         switch(Func)  
         {    
                case FC_PRI_RESET_LINK_STATES:   
                case FC_PRI_RESET_APP_STATES:  
                     DNP_AckReset();  
                     pdnp.L_Status = LST_ONLINE;       
                     break;
                       
                case FC_PRI_REQUEST_LINK_STATUS: //Primary request link status 
                     DNP_Respond_LST();  
                     break;  
                     
                case FC_PRI_TEST_LINK_STATES:        
                     DNP_ACK();       //  
                     break; 
                      
                case FC_PRI_UNCONFIRMED_USER_DATA://????????  
                     {  
                        //trdata.tData = (BYTE *)(malloc((size_t)DNP_TRAN_LAYER_LEN)) 
                        //if(trdata.tData == NULL) 
                        //     return -1;
                        
                        trlen = DNP_GetLinkLayerData(lpdu->data, datalen-10, &rx_trdata);
                          
                        if(trlen>0)
                        {
                           DNP_GetTransLayerData(&rx_trdata,trlen);  
                        }
                        //free(trdata.tData);
                        //trdata.tData = NULL;    
                     }   
                     break; 
                      
                case FC_PRI_CONFIRMED_USER_DATA:   
                     if(pdnp.L_Status == LST_ONLINE)  
                     {   
                          //trdata.tData = (BYTE *)(malloc((size_t)DNP_TRAN_LAYER_LEN)) 
                           
                          //if(trdata.tData == NULL) 
                          //   return -1;  

                          trlen = DNP_GetLinkLayerData(lpdu->data,datalen-10,&rx_trdata);  
                          if(trlen == 0) 
                          {    
                              pdnp.L_SendDfc = 1;  
                              DNP_NACK();       
                          }  
                          else if(trlen > 0)  
                          {  
                             pdnp.L_SendDfc = 0;  
                             DNP_ACK();        
                             DNP_GetTransLayerData(&rx_trdata,trlen);  
                          }
                          //free(trdata.tData);  
                          //trdata.tData = NULL; 
                     }  
                     break; 
                default:
                     break; 
         }  
    }   //end of " else  ???  "
} 




/*************************************************************************************/
//  Function:
//    int DNP_AppDataLen(BYTE Len)    
//
//  Description:
//      calculate the length of application data
//  Parameters:
//      Len: data length
//  Remarks:
//      The length returned is the application layer data plus the CRC
/*************************************************************************************/ 
int DNP_AppDataLen(BYTE Len)  
{  
   BYTE   Blocks;  
   BYTE   Res; 
   
   Blocks = Len/16;  
   Res = Len % 16; 
   return MIN(Blocks*18 + Res + 2*(Res!=0), DNP_LINK_LAYER_BLOCK_BYTES);  
  
}  
  
  
/*************************************************************************************/
//  Function:
//    int DNP_GetLinkLayerData(BYTE *buf, size_t buflen, DNP_TLAYER *ptrdata)   
//
//  Description:
//      ??????????(??CRC)
//  Parameters:
//      buf: point to Link layer Buffer
//      buflen:  Link layer data length
//      ptrdata: Point to Transport layer
//  Remarks:
//      ??????*buf??CRC????????DNP_TLAYER
/*************************************************************************************/
int DNP_GetLinkLayerData(BYTE *buf, size_t buflen, DNP_TLAYER *ptrdata)  
{  
      size_t     datalen; 
      BYTE       *data =(BYTE*)ptrdata; 
      size_t     block; 
      short      i, res;
      
      block = buflen/18;
      
      res = buflen%18;
      
      datalen = 0;
        
      if(buflen<5 || buflen > DNP_LINK_LAYER_BLOCK_BYTES)
            return -1;   //TH[1]+AC[1]+AFUNC[1]+CRC[2]=5 
              
      for(i=0; i<block; i++)  
      {    
           if (!IsCorrectCRC(buf, 16))
              return -1;
             
           memmove(data, buf,16);  
           data    += 16;  
           buf     += 18;  
           datalen += 16;  
      }  
      if(res>0)  
      {  
           if(res<=2)
           {
              return 0;   
           }
           
           if (!IsCorrectCRC(buf,res-2))
                return -1;
           
           memmove(data, buf, res-2);
             
           datalen += res-2;  
      }  
      return datalen;    
}   


/*************************************************************************************/
//  Function:
//    int DNP_GetTransLayerData(DNP_TLAYER *ptrdata,int trlen)  
//
//  Description:
//    This routine gets transport layer data.
//    ?????? 
//  Precondition:
//     None
//
//  Parameters:
//    ptrdata  --> point to Transport Layer data; 
//    trlen    --> data length
//  Returns:
//    no error return 1;
//    error    return 0;
//  Remarks:
//    None
/*************************************************************************************/    
int DNP_GetTransLayerData(DNP_TLAYER *ptrdata,int trlen)  
{  
      BYTE       *data = (BYTE*)&ptrdata->tData[0];   
      int        datalen = trlen - 1;  
      
      
      if(pdnp.A_RecvBufST != AST_EMPTY && pdnp.A_RecvBufST != AST_DONE)   
      {  
            return 0;                
      }  
       
      if(THFIR(ptrdata->TH))   
      {  
            pdnp.T_RecvSeq = THSEQ(ptrdata->TH); //(THSEQ(trdata.TH) +1)%64; ?frame sequence number.  
            pdnp.APDURecvPos = 0;  
            pdnp.APDURecvLen = 0;  
      }  
      else  
      {   
          if( pdnp.T_RecvSeq != THSEQ(ptrdata->TH))
               return 0;  
      }
        
      if(pdnp.APDURecvPos+datalen < DNP_APDU_LEN)  
      {  
              memmove(&pdnp.APDURecvBuf[pdnp.APDURecvPos], data, datalen);  
              pdnp.APDURecvPos += datalen;  
              pdnp.APDURecvLen = pdnp.APDURecvPos;  
              pdnp.A_RecvBufST = AST_DOING;   
      }  
      if(THFIN(ptrdata->TH))    
       {    
              pdnp.A_RecvBufST = AST_READY;  
              DNP_Respond_AppLayer();  
              pdnp.A_RecvBufST = AST_EMPTY;  
              return 1;      
       }
         
      pdnp.T_RecvSeq = (pdnp.T_RecvSeq +1) % 64;         
                  
      return 1;  
}  




/*************************************************************************************/
//  Function:
//    void DNP_RTU_Send_Frame(void)   
//
//  Description:
//    ????????????????????
//
//  Precondition:
//     None
//  Remarks:
//    None
/*************************************************************************************/  
void DNP_RTU_Send_Frame(void)  
{  
     
     static DWORD Timer0 = 0;
  
     switch(pdnp.L_Status)  
      {  
        case  LST_OFFLINE:  
              if(pdnp.A_IInWord & IIN_DEVICE_RESTART)  
              {  
                  if(CLOCK - pdnp.L_WaitClock >= TICK_SECOND*2ul)  
                  {
                  	pdnp.L_WaitClock = CLOCK;
                  	DNP_ResetDlk();  
                  }  
              }  
              break; 
                
        case  LST_WAIT:  
        case  LST_BUSY:  
              if(CLOCK - pdnp.L_WaitClock > TICK_SECOND*2ul)  
              {    
                   DNP_ReSendLink();  
                   pdnp.L_WaitClock = CLOCK;
                   pdnp.L_ReSendCnt++;
                     
                   if(pdnp.L_ReSendCnt>3)  
                   {
                   	pdnp.L_ReSendCnt = 0;  
                        pdnp.L_WaitClock = CLOCK; 
                        pdnp.L_Status    = LST_OFFLINE;  
                   }  
              }  
              break;
                 
        case  LST_ONLINE:  
              pdnp.L_WaitClock = CLOCK;
              pdnp.L_ReSendCnt = 0;  
                
              if(CLOCK - Timer0 > 10 * DNPv3_QUERY_INTERVAL)  //every 10 minutes, should update the clock
              {
              	   pdnp.A_IInWord |= IIN_NEED_TIME;
              	   Timer0 = CLOCK;
              }  
              DNP_Unsolicited_AllData();   
              DNP_aSend();  
              break; 
        default:
            
            break;  
     }  
}  
  

/*************************************************************************************/
//  Function:
//    int DNP_Unsolicited_AllData(void)  
//
//  Description:
//    Unsolicited CLASS0 data
//
//  Returns:
//    None
//
//  Remarks:
//    None
/*************************************************************************************/  
void DNP_Unsolicited_AllData(void)  
{  
    if (dnpCtr.class60_ready && dnpCtr.en_unsol)
    {
         if(pdnp.ASDUFilled)
              return;    
         
         DNP_Respond_Change();   
           
         pdnp.ASDUFunc   = AP_UNSOLICITED_CODE;  
         pdnp.ASDULen    = pdnp.ASDUPos;  
         pdnp.ASDUPos    = 0;  
         pdnp.ASDUFilled = 1; 
         dnpCtr.class60_ready = FALSE; 
    } 
}  
  

/**************************************************************************************/
//  Function:
//	void DNP_Respond_Object(BYTE*, size_t, BYTE, BYTE, BYTE, BYTE);//, long, long)
//
//  Summary:
//	Response Master request/Command with data object(maybe include 1 more object) 
//	
//  Description:
//	none
//
//  Precondition:
//	None
//
//  Parameters:
//        *data,        buffer pointer                            
//        datalen,      buffer data length                            
//        aFunc,        Application Function code                           
//        grp,          object group                       
//        var,          object variation                       
//        ob_ind_size,  object index size                    
//        start,        ?ob_ind_size=0 ?????? ???? 
//        count         ????                              
//      
//  Return Values:
//        the size of object(s)
/**************************************************************************************/  
size_t DNP_Respond_Object(BYTE *data, size_t datalen, BYTE aFunc, BYTE grp, BYTE var, BYTE ob_ind_size) //, long start, long count)
{  
    size_t offset = 0;  
            
    switch(aFunc)  
    {  
        case AP_READ_CODE:  
              switch(grp)  
              {  
                   case 0x3C: //Class 0 Data 
                        if(pdnp.ASDUFilled)  
                            break;    
                        DNP_Respond_Class();  //Inside call DNP_Respond_Data(grp,var)
                        break; 
                       
                   case 0x01:  //single-bit binary input with(without) status
                   case 0x02:  //binary input change with/without time(relative time)

                   case 0x52:  //Device Profile
                        if(pdnp.ASDUFilled)  
                            break;     
                        if (!DNP_Respond_Data(grp,var))
                           return -1;
                        break;
                   case 00:  
                   case 03:  //double bit input
                   case 04:  //double bit input Change
                   case 10:
                   case 12:                   
                   case 20:
                   case 21:
                   case 22:
                   case 23:
                   case 30:  //Analog Input
                   case 31:
                   case 32:  
                   case 33:
                   case 40: 
                   case 41:
                   case 70:
                   case 80:
                   case 81:
                   case 83:
                   case 85:
                   case 86:
                   case 87:
                   case 88:
                   case 90:
                   case 100:
                   case 101:
                        //pdnp.A_IInWord |=  IIN_OBJECT_UNKNOWN;
                        pdnp.A_IInWord |= IIN_FUNC_NOT_SUPPORTED;
                        return -1;
                          
                   default:
                        //pdnp.A_IInWord |=  IIN_OBJECT_UNKNOWN + IIN_PARAM_ERROR;  
                        return -1;   
                        break;  
              }  
              break; 
        case AP_ASSIGN_CLASS_CODE:
             dnpCtr.en_class60 = TRUE;
             XEEWrite1BYTE(DNPV3_CLASS60_ADDR, 0x01);
             return -1;
             break;
              
        case AP_INIT_DATA_CODE:       
        case AP_INIT_APP_CODE:       
             ConfigFactoryDefault();   //This function is in CustomHTTPApp.c
             break;
             
        case AP_ENABLE_UNSOLICITED_CODE:  
             dnpCtr.en_unsol = TRUE;
             XEEWrite1BYTE(DNPV3_UNSOLOCIT_ADDR, 0x01); 
             return -1;
             break; 
             
        case AP_START_APP_CODE:   
             return -1;
             break;
             
        //case AP_STOP_APP_CODE: 
        //     break;
             
        case AP_DISABLE_UNSOLICITED_CODE:
             dnpCtr.en_unsol = FALSE;
             XEEWrite1BYTE(DNPV3_UNSOLOCIT_ADDR, 0x00); 
             return -1;
             break;
               
        case AP_DELAY_MEASUREMENT_CODE: 
             if(pdnp.ASDUFilled) 
                  break;    
             pdnp.ASDUPos += DNP_Respond_DelayTime(&pdnp.ASDUBuf[pdnp.ASDUPos]);  
             pdnp.A_IInWord |= IIN_NEED_TIME;     
             break; 
        /***      
        case AP_SELECT_CODE: //3 select one or more control points at an outstation.These may be control relay output, analog outputs or pattern control blocks. 
        case AP_OPERATE_CODE://4 activate one or more control or analog outputs at an Outstation.
        case AP_DIRECT_OPERATE_CODE:  //5:to activate one or more outputs or setpoints at an Outstation.
        case AP_DIRECT_OPERATE_NO_RESP_CODE://6 :direct operate No Acknowledgement function
          
             if(grp==0x0C && var == 0x01)  //Control Relay Output block)  
             { 
             	  short Ob, max;  
             	  if (dnpCtr.domodel == DO_COMPLEMENTARY_2_OUTPUT)
                          max = MAX_OUTPUT_NUM/2;
                  else max = MAX_OUTPUT_NUM;
                       
                  if(ob_ind_size==1 && datalen>=12)  //1-octet index
                  { 
                      Ob = data[offset++];
                      if (Ob>max)
                      {
                         pdnp.A_IInWord |= IIN_PARAM_ERROR;
                         return -1;  
                      }
                      DNP_YKOP(aFunc,Ob,&data[offset],11);  
                      offset = 12;    
                  }   
                  if(ob_ind_size==2 && datalen>=13)  //2-Octet index
                  {
                      Ob = data[offset] + data[offset+1]*256; 
                      if (Ob>max)
                      {
                         pdnp.A_IInWord |= IIN_PARAM_ERROR;
                         return -1;  
                      }
                      offset += 2;  
                      DNP_YKOP(aFunc,Ob,&data[offset],11);  
                      offset = 13;    
                  }    
             }
             else 
             {
             	 pdnp.A_IInWord |= IIN_FUNC_NOT_SUPPORTED;
             }
             return -1;  
             break;  
        ***/ 
        case AP_WRITE_CODE:   
             switch(grp)  
             {  
               case 0x32:  //主站给子站对时   
                    pdnp.A_IInWord &= ~IIN_NEED_TIME;//0x0010;  
                    if(var==0x01)  //6 bytes  
                    //The time and date object is an information object that represents the absolute time of
                    //day and date. This object should be used for time-synchronization.
                    //Absolute Time is recorded as milliseconds since midnight, January 1st, 1970, at zero
                    //hours, zero minutes, zero seconds, and milliseconds.
                    {   
                            offset = ob_ind_size + 6;  
                            if(offset <= datalen && dnpCtr.en_syntime)  
                            { 
                            	data += ob_ind_size;  
                                DNP_SetTime(data, 6);    
                            }  
                    }  
                    else if(var==0x02)  //0x3202 TIME AND DATE WITH INTERVAL 
                    {  
                           //6 bytes ms  + 4 bytes Internal ms  
                            offset = ob_ind_size + 10;  
                            if(offset <= datalen && dnpCtr.en_syntime)  
                            {  
                               data += ob_ind_size;  
                               DNP_SetTime(data, 10);          
                            }  
                    } 
                    else if (var == 0x03) //Time and date CTO(common time of occurrence)
                    {
                    	   offset = ob_ind_size + 6;
                    	   if(offset <= datalen && dnpCtr.en_syntime)  
                            { 
                            	data += ob_ind_size;  
                                DNP_SetTime(data, 6);    
                            }  
                    } 
                    else 
                    {
                        return -1;  
                    }
                    break;  
                case 0x50:  //Data Object 80  
                    pdnp.A_IInWord &= ~IIN_DEVICE_RESTART;  
                    return -1;             
                    break;  
               default:
                   pdnp.A_IInWord |=  IIN_OBJECT_UNKNOWN;
                   return -1;  
                   break;  
             }  
             break;  //case AP_WRITE_CODE:
         
         default: 
             pdnp.A_IInWord |=  IIN_FUNC_NOT_SUPPORTED; 
             return -1;  
             break;  
       } // end switch(aFunc)
  
       return offset;  
} 

/**************************************************************************************/
//  Function:
//	void DNP_YKOP(BYTE aFunc,short Ob, BYTE *data, int datalen)
//
//  Summary:
//	Control Relay output Block and response
//	
//  Description:
//	The control relay output Block information object contains digital output control
//      parameters. These parameters define the type and duration of the digital output.
//      CtrlCode = data[0] & 0xf;    
//         0: null   
//         1: Pulse On - The point(s) is turned on for the specified on-time, turned off for the specified off-time and left in the off state.  
//         2: Pulse Off - The point(s) is turned off for the specified off-time, then turned on for the specified on-time and left in the on state.
//         3: Latch On - This latches the point(s) on.
//         4: Latch Off - This latches the point(s) off.
//         5-15: Undefined  
//      Status field
//      The success or failure of the requested control operation is returned in
//      the status field. The meaning of this field is determined as follows:
//      
//          0: Request accepted, initiated, or queued.
//          1: Request not accepted as the operate message was received after
//             the arm timer timed out. The arm timer was started when the
//             select operation for the same point was received.
//          2: No previous matching select message (i.e. an operate message
//             was sent to activate a control point that was not previously
//             armed with the select message.
//          3: Request not accepted as there were formatting errors in the control request (either select, operate, or direct operate).
//          4: Control operation not supported for this point.
//          5: Request not accepted, as the control queue is full or the point is already active.
//          6: Request not accepted because of control hardware problems.
//          7 - 127:Undefined.
//  Precondition:
//	None
//
//  Parameters:
//        aFunc,        Application function code                            
//        Ob,           Object index                       
//        *data,        incoming data pointer
//        datalen,      incoming data length                       
//  Return Values:
//      None
/**************************************************************************************/  
/****
//void DNP_YKOP(BYTE aFunc,short Ob, BYTE *data, int datalen)  
{    
     BYTE ctrcode, clear, queue, ttc, count;
     DWORD_VAL    on_msecs;
     DWORD_VAL    off_msecs;
     
    int L = 0,i; 
    
    //If the control code is NUL then no control operation is queued, and the
    //queue is cleared of all controls including the presently running control
    //if the clear attribute is set.
    //When the control function is executed and completed, it is removed
    //from the queue. If the control block for that operation had the queue
    //attribute set, the control operation is re-queued (to the back of the queue) for that point.
    queue = (data[0] & 0x10)>>4;
    
    //0: null   
    //1: Pulse On - The point(s) is turned on for the specified on-time, turned off for the specified off-time and left in the off state.  
    //2: Pulse Off - The point(s) is turned off for the specified off-time, then turned on for the specified on-time and left in the on state.
    //3: Latch On - This latches the point(s) on.
    //4: Latch Off - This latches the point(s) off.
    //5-15: Undefined
    ctrcode = data[0] & 0x0f; 
    
    //If the control operation has the clear attribute set, all control operations
    //are removed from the queue including the presently running control
    //and this control operation is performed.
    clear = (data[0] & 0x20)>>5;
    
    //trip/Close   00: NUL; 01: Close; 10: Trip
    ttc = (data[0] & 0xc0)>>6;
     
    //The Count field determines how many times the control is executed. If
    //the count is 0, do not execute the control. When the count reaches 0,the control is complete.
    count          = data[1]; 
    
    //The on-time field specifies the amount of time the digital output is to be turned on (may not apply to all control types).
    on_msecs.v[0]  = data[2]; 
    on_msecs.v[1]  = data[3];
    on_msecs.v[2]  = data[4];
    on_msecs.v[3]  = data[5];
    
    //The off-time field specifies the amount of time the digital output is to be turned off (may not apply to all control types).
    off_msecs.v[0] = data[6]; 
    off_msecs.v[1] = data[7];
    off_msecs.v[2] = data[8];
    off_msecs.v[3] = data[9];
    
    YK_STATUS = 0; //set 0 first;
    
    if (data[0] !=0)  //data[0]=0 Does not initiate an action or change an in-progress or pending command
    {
         if (clear && YKCtr[Ob].size != 0)
         {
              YKCtr[Ob].size = 0;
              YKCtr[Ob].rear = 0;
              YKCtr[Ob].front = 0;
              YKCtr[Ob].sm = SM_YK_HOME;
         }
         
         if (aFunc == AP_SELECT_CODE)
         {
              YKCtr[Ob].prefunc = AP_SELECT_CODE;
              YKCtr[Ob].timer = CLOCK;
         }
         else if (aFunc == AP_OPERATE_CODE)
         {
             if (YKCtr[Ob].prefunc != AP_SELECT_CODE)
             {
                  YK_STATUS = 2; 
                  //data[10] = 2;  No previous matching select message (i.e. an operate message was sent
                  //  to activate a control point that was not previously armed with the select message.
             }
             else 
             {
                  if (CLOCK - YKCtr[Ob].timer > DNP_SELECT_EXPIRE)   //DNP_SELECT_EXPIRE
                  {
                      YKCtr[Ob].prefunc = AP_CONFIRM_CODE;
                      YK_STATUS = 1; 
                      //Request not accepted as the operate message was received after
                      //the arm timer timed out. The arm timer was started when the
                      //select operation for the same point was received.
                  } 
             }            
         }
                   
         if (dnpCtr.domodel == DO_COMPLEMENTARY_2_OUTPUT)
         {    
              if ((ttc == TC_TRIP && YKCtr[Ob].state == ctrcode) ||
                 (ttc == TC_CLOSE && YKCtr[Ob].close_st == ctrcode))
              {
                  YK_STATUS = 5;   //point is already active
              }
              if (ttc == TC_TRIP && (ctrcode == RELAY_ST_LATCH_ON || ctrcode == RELAY_ST_LATCH_OFF))
              {
                  YK_STATUS = 4;   //Control operation not supported for this point
              }
         }
         else 
         {
              if (YKCtr[Ob].state == ctrcode)
         	  YK_STATUS = 5;   //point is already active
         }
         
         if (YK_STATUS == 0 && aFunc != AP_SELECT_CODE) 
         {
            if (!DNP_YK_Add2Queue(Ob, queue, ctrcode, ttc, count, on_msecs, off_msecs))
                  YK_STATUS = 5;   //Request not accepted, as the control queue is full.
        }
    }
    //else  //don't change anything, reply it with the recv data
    //{
    //}
    
    pdnp.A_YKBuf[L++] = 0x0C;  
    pdnp.A_YKBuf[L++] = 0x01;  
    //pdnp.A_YKBuf[L++] = 0x28; 
    pdnp.A_YKBuf[L++] = qc;
    if (qc == 0x17)
    { 
        pdnp.A_YKBuf[L++] = 0x01; //count
        pdnp.A_YKBuf[L++] = Ob&0xff;  
    }
    else if (qc == 0x28)
    {
        pdnp.A_YKBuf[L++] = 0x01; //count
        pdnp.A_YKBuf[L++] = 0x00; //count  
        pdnp.A_YKBuf[L++] = Ob&0xff;  
        pdnp.A_YKBuf[L++] = (Ob>>8)&0xff; 	
    }
    
    memmove(&pdnp.A_YKBuf[L],data,datalen);    
    L += datalen;  
    pdnp.A_YKLen = L;
     
    //if (aFunc != AP_DIRECT_OPERATE_NO_RESP_CODE) 
    //{
         DNP_YK_BACK(); //echo request
    //}
           
    pdnp.A_YKLen = 0; 
}
***/


/**************************************************************************************/
//  Function:
//	int   dnp_Back_YK(void) 
//
//  Summary:
//	Echo request
//	
//  Description:
//	The control relay output Block information object contains digital output control
//      parameters. These parameters define the type and duration of the digital output.
//  Precondition:
//	None
//
//  Parameters:
//      None                    
     
//  Return Values:
//        1
/**************************************************************************************/   
//void DNP_YK_BACK(void)   
//{  
//       
//      if(pdnp.ASDUFilled || pdnp.A_YKLen==0)
//           return; 
//             
//      memmove(pdnp.ASDUBuf, pdnp.A_YKBuf, pdnp.A_YKLen);   
//  
//      pdnp.ASDUFunc   = AP_RESPONSE_CODE;//AP_UNSOLICITED_CODE;  
//      pdnp.ASDULen    = pdnp.A_YKLen;  
//      pdnp.ASDUPos    = 0;  
//      pdnp.ASDUFilled = 1;
//      DNP_aSend(); 
//      pdnp.isResponse = TRUE;  
//}    

#define QUEUE_HEAD          q[YKCtr[i].front]
/**************************************************************************************/
//  Function:
//	void DNP_YK_Execute(void)
//
//  Summary:
//	
//  Description:
//
//  Precondition:
//	None
//
//  Parameters:
//      None                    
/**************************************************************************************/ 
/***
//void DNP_YK_Execute(void)
{
    BYTE i, relay_num;
    static BYTE relay;

    if (dnpCtr.domodel == DO_COMPLEMENTARY_2_OUTPUT)
        relay_num = MAX_OUTPUT_NUM/2;
    else 
        relay_num = MAX_OUTPUT_NUM;
    
   for(i=0; i<relay_num; i++)
   { 
       if (YKCtr[i].size == 0)
           continue;  //go to next output
         
       switch(YKCtr[i].sm)
       {
           case SM_YK_HOME:
                if (YKCtr[i].QUEUE_HEAD.count >0)
                {
                    YKCtr[i].QUEUE_HEAD.count--;
                }
                else 
                {
                    YKCtr[i].sm = SM_YK_END;
                    break;
                }
                
                if (YKCtr[i].QUEUE_HEAD.ctrcode == RELAY_ST_NULL)
                {
                    YKCtr[i].sm = SM_YK_END;
                    break;
                }
                else if ((YKCtr[i].QUEUE_HEAD.ctrcode == RELAY_ST_PLUSE_ON)||
                         (YKCtr[i].QUEUE_HEAD.ctrcode == RELAY_ST_LATCH_ON))
                    YKCtr[i].sm = SM_YK_START_ACTIVE;
                else if ((YKCtr[i].QUEUE_HEAD.ctrcode == RELAY_ST_PLUSE_OFF)||
                         (YKCtr[i].QUEUE_HEAD.ctrcode == RELAY_ST_LATCH_OFF))
                    YKCtr[i].sm = SM_YK_START_INACTIVE;	
                    
                if (YKCtr[i].QUEUE_HEAD.ttc == TC_TRIP)
                {
                     if (i==0)
                        relay = FIRST_TRIP_OUTPUT;
                    else if (i==1)
                        relay = SECOND_TRIP_OUTPUT; 
                }
                else if (YKCtr[i].QUEUE_HEAD.ttc == TC_CLOSE)
                {
                    if (i==0)
                       relay = FIRST_CLOSE_OUTPUT;
                    else if (i==1)
                       relay = SECOND_CLOSE_OUTPUT;
                }
                else 
                   relay = i+4;
                break;
                
           case SM_YK_START_ACTIVE:
                SetBit(&CurrentOutputState,relay);
                YKCtr[i].timer = CLOCK;
                YKCtr[i].sm = SM_YK_ACTIVE_TIME;
                //break;
                
           case SM_YK_ACTIVE_TIME:
                if ((YKCtr[i].QUEUE_HEAD.ctrcode == RELAY_ST_PLUSE_ON) ||
                    (YKCtr[i].QUEUE_HEAD.ctrcode == RELAY_ST_PLUSE_OFF)) 
                {
                    if (CLOCK - YKCtr[i].timer < YKCtr[i].QUEUE_HEAD.on_msecs.Val * TICK_MILSECOND)
                         break;
                    if (YKCtr[i].QUEUE_HEAD.ctrcode == RELAY_ST_PLUSE_ON)
                         YKCtr[i].sm = SM_YK_START_INACTIVE;
                    else if (YKCtr[i].QUEUE_HEAD.ctrcode == RELAY_ST_PLUSE_OFF)
                         YKCtr[i].sm = SM_YK_END;   
                }
                else //RELAY_ST_LATCH_OFF or RELAY_ST_LATCH_ON
                {
                    YKCtr[i].sm = SM_YK_END;
                }
                break;
                
           case SM_YK_START_INACTIVE:
                ClearBit(&CurrentOutputState,relay);
                YKCtr[i].timer = CLOCK;
                YKCtr[i].sm = SM_YK_INACTIVE_TIME;
                //break;
                
           case SM_YK_INACTIVE_TIME:
                if ((YKCtr[i].QUEUE_HEAD.ctrcode == RELAY_ST_PLUSE_ON)||
                    (YKCtr[i].QUEUE_HEAD.ctrcode == RELAY_ST_PLUSE_OFF))
                {
                    if (CLOCK - YKCtr[i].timer < YKCtr[i].QUEUE_HEAD.off_msecs.Val * TICK_MILSECOND)
                        break;
                    if (YKCtr[i].QUEUE_HEAD.ctrcode == RELAY_ST_PLUSE_ON)
                        YKCtr[i].sm = SM_YK_END;
                    else if (YKCtr[i].QUEUE_HEAD.ctrcode == RELAY_ST_PLUSE_OFF)
                        YKCtr[i].sm = SM_YK_START_ACTIVE;    
                }
                else 
                {
                    YKCtr[i].sm = SM_YK_END;
                }
                break;
                
           case SM_YK_END:
                if (YKCtr[i].QUEUE_HEAD.count == 0)
                {
                     YKCtr[i].size--; 
                     YKCtr[i].front++;
                     if (YKCtr[i].front > DNP_QUEUE_LEN-1)
                          YKCtr[i].front = 0;
                }
                YKCtr[i].sm = SM_YK_HOME;
                break;
           default:
                break;
       } //end while
   }//end if
}
***/
/**************************************************************************************/
//  Function:
//	int DNP_YK_Add2Queue(BYTE Ob, BYTE enq, BYTE ctrcode, BYTE ttc, BYTE count, DWORD_VAL on_msecs, DWORD_VAL  off_msecs)
//
//  Summary:
//	
//  Description:
//
//  Precondition:
//	None
//
//  Parameters:
//                        
/**************************************************************************************/
//int DNP_YK_Add2Queue(BYTE Ob, BYTE enq, BYTE ctrcode, BYTE ttc, BYTE count, DWORD_VAL on_msecs, DWORD_VAL  off_msecs)
//{
//      if (enq)
//      {
//           YKCtr[Ob].size++;
//           if (YKCtr[Ob].size > DNP_QUEUE_LEN)
//           {
//                 YKCtr[Ob].size--;
//                 return 0;
//           }	
//      } 
//      else 
//      {
//           YKCtr[Ob].size = 1;	
//      }
//          
//      YKCtr[Ob].q[YKCtr[Ob].rear].count         = count;
//      
//      YKCtr[Ob].q[YKCtr[Ob].rear].ctrcode       = ctrcode; 
//      
//      YKCtr[Ob].q[YKCtr[Ob].rear].ttc           = ttc;
//      
//      YKCtr[Ob].q[YKCtr[Ob].rear].on_msecs.Val  = on_msecs.Val;
//      
//      YKCtr[Ob].q[YKCtr[Ob].rear].off_msecs.Val = off_msecs.Val;
//      
//      if (enq)
//      {
//          YKCtr[Ob].rear++;
//          
//          if (YKCtr[Ob].rear > DNP_QUEUE_LEN -1)
//                YKCtr[Ob].rear = 0;
//      }
//      else 
//          YKCtr[Ob].rear = 1;
//          
//     return 1;
//      
//}



 
//*************************************************************************************/
//  Function:
//    void DNP_Respond_Data(BYTE grp,BYTE var)  
//
//  Description:
//     ??/??????  All data will put into ASDUBuf[] with ASDUPos as index.
//  Remarks:
//    None
//*************************************************************************************/ 
int DNP_Respond_Data(BYTE grp,BYTE var)  
{  
     int len = 0;
     switch(grp)  
     {  
           case 0x01:  //Binary Input    
                if(var==0x01) //targ==0x0101 ??YX?        --static 
                {  
                    len = Getdigit0101(&pdnp.ASDUBuf[pdnp.ASDUPos]);
                    if (len == 0)
                       return 0;
                    pdnp.ASDUPos += len;  
                }
                else   //  targ==0x0102   //??Status--static   
                {
                    len = Getdigit0102(&pdnp.ASDUBuf[pdnp.ASDUPos]);
                    if (len == 0)
                       return 0;
                    pdnp.ASDUPos += len;
                }
                break; 
                      
           case 0x02:  //Binary Input Change
                if(var==0x01) //  targ==0x0201      --event   no time 
                 { 
                     len = Getdigit0201(&pdnp.ASDUBuf[pdnp.ASDUPos]);
                     if (len == 0)
                       return 0;
                     pdnp.ASDUPos += len;  
                 }
                else //if(var==0x02 || var==0x03)// targ==0x0202    -- event with time   
                 {
                     len = Getdigit0202(&pdnp.ASDUBuf[pdnp.ASDUPos]);
                     if (len == 0)
                       return 0;
                     pdnp.ASDUPos += len; 
                 }
                break;
                
           //case 0x0A:  //DO  Binary Output 
           //     if (var == 0x01)  //Binary Output  targ ==0x0A01
           //     {
           //        len = GetDigit0A01(&pdnp.ASDUBuf[pdnp.ASDUPos]);
           //        if (len == 0)
           //            return 0;
           //        pdnp.ASDUPos += len;
           //     }
           //     else// if (var == 0x02) //BINARY OUTPUT STATUS   targ ==0x0A02
           //     {
           //        len = GetDigit0A02(&pdnp.ASDUBuf[pdnp.ASDUPos]);
           //        if (len == 0)
           //            return 0;
           //        pdnp.ASDUPos += len; 
           //     }
           //     break;      
                           
           //case 0x1E:  //30 Analog Input
           //     if(var==02) //targ ==0x1E02   16-bit Analog Input + FLAG  static 
           //     {  
           //          pdnp.ASDUPos += Getana16Fdata(&pdnp.ASDUBuf[pdnp.ASDUPos]);  
           //     }
           //     else if (var == 04)   //targ ==0x1E04  16-bit       static 
           //     {  
           //          pdnp.ASDUPos += Getana16data(&pdnp.ASDUBuf[pdnp.ASDUPos]);  
           //     }
           //     break; 
                  
           //case 0x20:   //16-Bit Analog Change event without time
           //      //targ ==0x2002   16 bit +FLAG  EVENT  
           //     pdnp.ASDUPos += Getana16data2002(&pdnp.ASDUBuf[pdnp.ASDUPos]);  
           //    break; 
           //
           case 0x52: ////Data Object 82 - Variation: 01 Device Profile
               pdnp.ASDUPos += GetProfile5201(&pdnp.ASDUBuf[pdnp.ASDUPos]);
               break;
     } //end switch 
     return 1; 
}  



//*************************************************************************************/
//  Function:
//    BOOL DNP_Respond_Class(void)  
//
//  Description:
//     ?????? 
//  Remarks:
//    None
//*************************************************************************************/  
void DNP_Respond_Class(void)  
{  
      //DNP_Respond_Data(0x02, 0x02);
      DNP_Respond_Data(0x01, 0x02);
     // DNP_Respond_Data(0x0A, 0x02);
}  

//*************************************************************************************/
//  Function:
//    BOOL DNP_Respond_Change(void)  
//
//  Description:
//     ?????? 
//  Remarks:
//    None
//*************************************************************************************/  
void DNP_Respond_Change(void)  
{  
      //DNP_Respond_Data(0x02, 0x02);
      DNP_Respond_Data(0x02, 0x02);
     // DNP_Respond_Data(0x0A, 0x02);
}  

//*************************************************************************************/
//  Function:
//    int DNP_Respond_AppLayer(void)  
//
//  Description:
//    
//  Remarks:
//    None
//*************************************************************************************/ 
int DNP_Respond_AppLayer(void)  
{  
    unsigned char  grp;  
    unsigned char  var;  
    //unsigned char  qc;  
    int            udlen = 0;            //1 AC + 1 FC    
    int            index = 0;  
    int            count = 0;  
    int            start = 0,stop;  
    unsigned char  ob_ind_size;      
    int            offset;
    
    DNP_ALAYER     *papp; 
     
    BYTE           aSeq,aCon,aFunc;  
    
    papp = (DNP_ALAYER*)pdnp.APDURecvBuf;
      
    if(pdnp.A_RecvBufST != AST_READY || pdnp.APDURecvLen<2)
    {
         return -1; 
    }
      
    aSeq = APSEQ(papp->AC);    
    aCon = APCON(papp->AC);  
    aFunc = papp->FC;  
      
    if(aSeq<16)   //master station requests and all Outstation responses(NOT Unsolicited Responses)
    {
         pdnp.A_RecvSeq1 = aSeq;
    }
    else  //unsolicited responses from Outstations
    {
    	 pdnp.A_RecvSeq2 = aSeq;
    }  
  
    if(aCon)  //indicates the sending application is expecting a confirmation from the receiving application  
    {         // of the reception of the fragment.  
         DNP_Confirm_APCI();  //  应用层控制字节（APCON=0X20：必须确认） 
    }
      
    if(aFunc == AP_CONFIRM_CODE && pdnp.A_SendBufST == AST_WAITACK)  
    {  
        pdnp.A_SendBufST = AST_DONE;// last time the application layer already sent out
    }  
  
    if(pdnp.ASDUFilled == FALSE)  //ASDUBuf is not filled
    {  
        pdnp.ASDULen = pdnp.ASDUPos = 0;  
    } 
            
    udlen = pdnp.APDURecvLen - 2; 
     
    if(pdnp.DIR) //Master station 
    {        
       index = 2;  
    } 
      
    while(udlen >= index + 3)       //2OB +1QC  
    {  
            grp = papp->aData[index++];  
            var = papp->aData[index++];  
            qc  = papp->aData[index++];   
              
            if((qc & 0xf) >= 10)
            //This Qualifier Code values are reserved and should not be used(10 12 13 14 15) 
            //11 is used to specify objects when other Qualifier Codes are inadequate
            {   
                return -1;    
            }  
            else  
            {  
  
                 switch((qc & 0x70)>>4)       
                 {  
                        case 0:ob_ind_size=0; break;   
                        case 1:ob_ind_size=1; break;   //1 octet identifier size
                        case 2:ob_ind_size=2; break;   //2 octet identifier size
                        case 3:ob_ind_size=4; break;   //4 octet identifier size
                        default:return -1;      
                                            
                 }   
                  
                switch(qc & 0xf)  
                {  
                        case 0:    //8 bit start?stop  in range  
                        case 3:     
                             //if(udlen < index+2)
                             //     return -1 ;  
                             start = papp->aData[index++];  
                             stop  = papp->aData[index++];  
                             count = stop - start + 1;  
                             break;  
                        case 1:    //16 bit start?stop  in range  
                        case 4:  
                             if(udlen < index + 4)
                                 return -1;  
                             start = papp->aData[index+1]*256 + papp->aData[index];  
                             index += 2;  
                             stop = papp->aData[index+1]*256 + papp->aData[index];  
                             index += 2;  
                             count = stop - start + 1;  
                             break;  
                        case 2:    //32 bit start?stop  in range  
                        case 5:  
                             if(udlen < index + 8)
                                 return -1;  
                             start = papp->aData[index+3]*0x1000000 + papp->aData[index+2]*0x10000 
                                     + papp->aData[index+1]*0x100 + papp->aData[index]; 
                                      
                             index += 4; 
                              
                             stop = papp->aData[index+3]*0x1000000 + papp->aData[index+2]*0x10000 
                                    + papp->aData[index+1]*0x100 + papp->aData[index]; 
                                     
                             index += 4;  
                             count = stop - start + 1;  
                             break;  
              
                        case 6:  //range   
                             count = 1;    
                             break; 
                              
                        case 7:   //8 bit single field quantity
                             if(udlen < index + 1)
                                  return -1;  
                             count = papp->aData[index];  
                             index++;  
                             break;
                               
                        case 8:  //16 bit single field quantity
                             if(udlen < index + 2)
                                 return -1;  
                             count = papp->aData[index+1]*256 + papp->aData[index];  
                             index += 2;  
                             break;
                               
                        case 9:  //32 bit single field quantity
                             if(udlen < index + 4)
                                  return -1;  
                             count = papp->aData[index+3]*0x1000000 + papp->aData[index+2]*0x10000 
                                     + papp->aData[index+1]*0x100 + papp->aData[index];  
                             index+=4;  
                               
                             break;  
                        default:  
                             return -1;  
                } // end switch 
            } //end else  
            if(pdnp.DIR == 0) //This is a outstation  
            {        
                   offset = DNP_Respond_Object(&papp->aData[index], udlen - index,  papp->FC, grp, var,ob_ind_size);//, start,count);  
                   
                   if(offset<0)  
                       break;  
                   else 
                       index += offset;  
            }  
    } //end while
   
    if(aFunc == AP_DELAY_MEASUREMENT_CODE)//HARRIS  
    {  
         if(!pdnp.ASDUFilled)   
         {   
             pdnp.ASDUPos += DNP_Respond_DelayTime(&pdnp.ASDUBuf[pdnp.ASDUPos]);  
             pdnp.A_IInWord |= IIN_NEED_TIME;     
         }  
    }  
    if(pdnp.ASDUPos == 0)  
    {  
      if(aFunc != AP_CONFIRM_CODE && !pdnp.isResponse)  
          DNP_Respond_APCI(); 
      pdnp.isResponse = FALSE;
    }  
    else  //ASDUBuf is filled 
    {  
          pdnp.ASDUFunc   = AP_RESPONSE_CODE;  
          pdnp.ASDULen    = pdnp.ASDUPos;  
          pdnp.ASDUPos    = 0;  
          pdnp.ASDUFilled = 1;  
          DNP_aSend(); 
    }  
    
    return 1;  
}  

/*************************************************************************************/
//  Function:
//    int DNP_Respond_DelayTime(BYTE *buf)  
//
//  Description:
//    
//  Remarks:
//    None
/*************************************************************************************/ 
int DNP_Respond_DelayTime(BYTE *buf)  
{  
     size_t datalen = 0;  
     
     buf[datalen++] = 0x34; //grp  
     buf[datalen++] = 0x02; //var   
     buf[datalen++] = 0x07; //qc Qualifier Codes 7, 8 and 9 are used to indicate that the Range Field consists of
                            //a single count indicating the number of data objects in question.   
     buf[datalen++] = 0x01;  //Range, [0..1], 2 byte data
     buf[datalen++] = 0x0a;//10;    
     buf[datalen++] = 0x00;//0x00;  
           
     return datalen;  
}  

/*************************************************************************************/
//  Function:
//    size_t  Getdigit0101(BYTE *buf)  
//
//  Description:
//     Put 4 Input States.
//  Remarks:
//    None
/*************************************************************************************/ 
size_t  Getdigit0101(BYTE *buf)  
{  
     buf[0] = 0x01; //grp //  
     buf[1] = 0x01; //var  
     buf[2] = 0x07; //qc   1-octet count of objects
     buf[3] = 4;    //4 Objects, Only 1-BYTE  
       
     buf[4] =  ~CurrentInputState;
 
     return 5;  
} 

/*************************************************************************************/
//  Function:
//    size_t  Getdigit0102(BYTE *buf) 
//
//  Description:
//       The 4 Bytes are for 4 Inputs 
//
//      "The on-line bit" indicates that the binary input point has been read successfully.
//      If this field is set to off-line, the state of the digital point may not be correct.
//
//      "The restart bit" indicates that the field device that originated the data object is
//      currently restarting. This device may be the device reporting this data object.
//
//      "The communication lost bit" indicates that the device reporting this data object
//      has lost communication with the originator of the data object.
//
//      "The remote forced data bit" indicates that the state of the binary input has been
//      forced to its current state at a device other than the end device.
//
//      "The local forced data bit indicates" that the state of the binary input has been
//      forced to its current state at the end device.
//
//      "The chatter filter bit" indicates that the binary input point has been filtered in
//      order to remove unneeded transitions in the state of the point.
//
//      "The state bit" indicates the current state of the binary input point. 
//  Remarks:
//     Object Coding:
//                   7 | 6 | 5 | 4 | 3 | 2 | 1 | 0
//       BS8 [0..7]
//       On-line              = BS1 [0] <0, off-line; 1, on-line>
//       Restart              = BS1 [1] <0, normal; 1, restart>
//       Communication lost   = BS1 [2] <0, normal; 1, lost>
//       Remote forced data   = BS1 [3] <0, normal; 1, forced>
//       Local forced data    = BS1 [4] <0, normal; 1, forced>
//       Chatter filter       = BS1 [5] <0, normal; 1, filter on>
//       Reserved             = BS1 [6] <0>
//       State                = BS1 [7] <0, 1 BIN>
/*************************************************************************************/
size_t  Getdigit0102(BYTE *buf)  
{  
    BYTE state, i;
    BYTE datalen =0;
        
    buf[datalen++] = 0x01; //grp  
    buf[datalen++] = 0x02; //var   
    buf[datalen++] = 0x00; //qc  1-octet count of objects.
    buf[datalen++] = 0; //start   
    buf[datalen++] = 3; //stop  

    for (i=0; i<MAX_INPUT_NUM; i++)
    {
       state = IsSet(~CurrentInputState,i); 
       buf[datalen++] = state<<7 | 0x01; // 0x01 is the binary input status
    }
      
    return 9;  
} 

/*************************************************************************************/
//  Function:
//    size_t  Getdigit0102(BYTE *buf) 
//
//  Description:
//       Binary Input change without time
//      "The on-line bit" indicates that the binary input point has been read successfully.
//      If this field is set to off-line, the state of the digital point may not be correct.
//
//      "The restart bit" indicates that the field device that originated the data object is
//      currently restarting. This device may be the device reporting this data object.
//
//      "The communication lost bit" indicates that the device reporting this data object
//      has lost communication with the originator of the data object.
//
//      "The remote forced data bit" indicates that the state of the binary input has been
//      forced to its current state at a device other than the end device.
//
//      "The local forced data bit indicates" that the state of the binary input has been
//      forced to its current state at the end device.
//
//      "The chatter filter bit" indicates that the binary input point has been filtered in
//      order to remove unneeded transitions in the state of the point.
//
//      "The state bit" indicates the current state of the binary input point. 
//  Remarks:
//     Object Coding:
//                  | 7 | 6 | 5 | 4 | 3 | 2 | 1 | 0 |
//        BS8 [0..7]
//       On-line              = BS1 [0] <0, off-line; 1, on-line>
//       Restart              = BS1 [1] <0, normal; 1, restart>
//       Communication lost   = BS1 [2] <0, normal; 1, lost>
//       Remote forced data   = BS1 [3] <0, normal; 1, forced>
//       Local forced data    = BS1 [4] <0, normal; 1, forced>
//       Chatter filter       = BS1 [5] <0, normal; 1, filter on>
//       Reserved             = BS1 [6] <0>
//       State                = BS1 [7] <0, 1 BIN>
/*************************************************************************************/
size_t Getdigit0201(BYTE *buf)  
{  
    BYTE state, i,quantity=0;
    BYTE datalen = 0;
    
     buf[0] = 0x02; //grp //  
     buf[1] = 0x01; //var  
     buf[2] = 0x17; //qc   the Format is | Quantity | Index 1+ Data Object 1| ... |Index n+Data Object n|
     datalen = 4; 
     for (i=0; i<MAX_INPUT_NUM; i++)
     {
         if (dnpioStatus[i].isChange)
         {
             //dnpioStatus[i].isChange = FALSE;
             quantity++;
             //Data Object
             buf[datalen++] = i;
             state = IsSet(~CurrentInputState,i);  
             buf[datalen++] = state<<7 | 0x01; // 0x01 is the binary input status
         }
    }
    buf[3] = quantity;    // Only 1-BYTE 

    if (quantity!=0)
        return datalen;     
    else 
        return 0;
}


/*************************************************************************************/
//  Function:
//    size_t  Getdigit0202(BYTE *buf) 
//
//  Description:
//       Binary Input change with time
//      "The on-line bit" indicates that the binary input point has been read successfully.
//      If this field is set to off-line, the state of the digital point may not be correct.
//
//      "The restart bit" indicates that the field device that originated the data object is
//      currently restarting. This device may be the device reporting this data object.
//
//      "The communication lost bit" indicates that the device reporting this data object
//      has lost communication with the originator of the data object.
//
//      "The remote forced data bit" indicates that the state of the binary input has been
//      forced to its current state at a device other than the end device.
//
//      "The local forced data bit indicates" that the state of the binary input has been
//      forced to its current state at the end device.
//
//      "The chatter filter bit" indicates that the binary input point has been filtered in
//      order to remove unneeded transitions in the state of the point.
//
//      "The state bit" indicates the current state of the binary input point.
//      "Time of occurrence" is recorded as milliseconds since midnight, January 1st, 1970, at
//           zero hours, zero minutes, seconds, and milliseconds. 
//  Remarks:
//     Object Coding:
//                              FLAG
//                  | 7 | 6 | 5 | 4 | 3 | 2 | 1 | 0 |
//                  |       TIME OF OCCURRENCE      |    
//                  | 7 | 6 | 5 | 4 | 3 | 2 | 1 | 0 |
//                  | 15| 14| 13| 12| 11| 10| 9 | 8 |
//                  | 23| 22| 21| 20| 19| 18| 17| 16|
//                  | 31| 30| 29| 28| 27| 26| 25| 24|
//                  | 39| 38| 37| 36| 35| 34| 33| 32|
//                  | 47| 46| 45| 44| 43| 42| 41| 40| 
//        SQ2 {FLAG       =   BS8 [0..7]
//            Time of Occurrence = UI48[0..47] < 2^48 -1 ms
//            }       
//       On-line              = BS1 [0] <0, off-line; 1, on-line>
//       Restart              = BS1 [1] <0, normal; 1, restart>
//       Communication lost   = BS1 [2] <0, normal; 1, lost>
//       Remote forced data   = BS1 [3] <0, normal; 1, forced>
//       Local forced data    = BS1 [4] <0, normal; 1, forced>
//       Chatter filter       = BS1 [5] <0, normal; 1, filter on>
//       Reserved             = BS1 [6] <0>
//       State                = BS1 [7] <0, 1 BIN>
/*************************************************************************************/
size_t Getdigit0202(BYTE *buf)  
{  
    BYTE state, i,j, quantity=0;
    BYTE datalen = 0;
    QWORD  UTCMiSeconds;
    QWORD_VAL  utcms;
        
    buf[0] = 0x02; //grp  
    buf[1] = 0x02; //var   
    buf[2] = 0x17; //qc   the Format is | Quantity | Index 1+ Data Object 1| ... |Index n+Data Object n|
    //buf[datalen++] = 0; //Quantity  
    datalen = 4; //skip the Quantity of object first
    for (i=0; i<MAX_INPUT_NUM; i++) //
    {
         if (dnpioStatus[i].isChange)
         {
             //dnpioStatus[i].isChange = FALSE;
             quantity++;
             //Data Object
             buf[datalen++] = i;
             state = IsSet(~CurrentInputState,i);  
             buf[datalen++] = state<<7 | 0x01; // 0x01 is the binary input status
             
             LocalTime2UTC(&dnpioStatus[i].eventTime, &dnpioStatus[i].eventDate, &utcms.Val); //This function is in SNTP.c
             // utcms.Val = UTCMiSeconds;
             for(j=0;j<6; j++)
             {
                buf[datalen++] = utcms.v[j];
             }
        }
    }

    buf[3] = quantity; //Quantity 
    
    if (quantity!=0)
        return datalen;     
    else 
        return 0;
}

/*************************************************************************************/
//  Function:
//    size_t  GetDigit0A01(BYTE *buf) 
//
//  Description:
//      Binary Output
//  Remarks:
//       Object Coding:   | 0 |
//       BS1 [0..0]
//       State = BS1 [0] <0,1 BIN>
//       
//       Transmission of the data object is always pre-formed in complete octets, with
//       unoccupied bit positions set to zero. The following example illustrates the packing of
//       n of these data objects:
//          | 7 | 6 | 5 | 4 | 3 | 2 | 1 | 0 |
//          |15 | 14| 13| 12| 11| 10| 9 | 8 |
//               ..........
//          | 0 | 0 | 0 | 0 |n-1|n-2|n-3|n-4|
/*************************************************************************************/
/*** 
//size_t GetDigit0A01(BYTE *buf)  
{  
    
    buf[0] = 0x0A; //grp //  
    buf[1] = 0x01; //var  
    buf[2] = 0x07; //qc   //1-octet count of objects
    buf[3] = 4;    //4 Objects, in Only 1-BYTE.  
    buf[4] =  CurrentOutputState>>4;
 
    return 5;  
}  
***/
/*************************************************************************************/
//  Function:
//    size_t GetDigit0A02(BYTE *buf)  
//
//  Description:
//       The 4 Bytes are for 4 Outputs 
//
//      "The on-line bit" indicates that the binary input point has been read successfully.
//      If this field is set to off-line, the state of the digital point may not be correct.
//
//      "The restart bit" indicates that the field device that originated the data object is
//      currently restarting. This device may be the device reporting this data object.
//
//      "The communication lost bit" indicates that the device reporting this data object
//      has lost communication with the originator of the data object.
//
//      "The remote forced data bit" indicates that the state of the binary input has been
//      forced to its current state at a device other than the end device.
//
//      "The local forced data bit indicates" that the state of the binary input has been
//      forced to its current state at the end device.
//
//      "The chatter filter bit" indicates that the binary input point has been filtered in
//      order to remove unneeded transitions in the state of the point.
//
//      "The state bit" indicates the current state of the binary input point. 
//  Remarks:
//     Object Coding:
//                   7 | 6 | 5 | 4 | 3 | 2 | 1 | 0
//       BS8 [0..7]
//       On-line              = BS1 [0] <0, off-line; 1, on-line>
//       Restart              = BS1 [1] <0, normal; 1, restart>
//       Communication lost   = BS1 [2] <0, normal; 1, lost>
//       Remote forced data   = BS1 [3] <0, normal; 1, forced>
//       Local forced data    = BS1 [4] <0, normal; 1, forced>
//       Chatter filter       = BS1 [5] <0, normal; 1, filter on>
//       Reserved             = BS1 [6] <0>
//       State                = BS1 [7] <0, 1 BIN>
/*************************************************************************************/
/***
//size_t GetDigit0A02(BYTE *buf)  
{  
    BYTE state, i;
    BYTE datalen = 0;
        
    buf[datalen++] = 0x0A; //grp  
    buf[datalen++] = 0x02; //var   
    buf[datalen++] = 0x07; //qc  
    buf[datalen++] = MAX_OUTPUT_NUM; //start  

    for (i=0; i<MAX_OUTPUT_NUM; i++)
    {
       state = IsSet(CurrentOutputState,i+4);  
       buf[datalen++] = state<<7 | 0x01; // 0x01 is the binary input status
    }
      
    return MAX_OUTPUT_NUM+4;
} 
****/

size_t GetProfile5201(BYTE *buf)  
{
     buf[0] = 0x52; //grp 
     buf[1] = 0x01; //var
     buf[2] = 0x06; //Objects packed without a prefix, no range field used, Implies all values
     
     buf[3] = 0x06; //The bit positions 0 .. 63 correspond to DNP Application Layer function codes 0 to 63.
     buf[4] = 0x04; //For request function codes beyond 63
     buf[5] = 0x00;
     buf[6] = 0x00;
     buf[7] = 0x00;
     buf[8] = 0x00;
     buf[9] = 0x00;
     buf[10] = 0x00;
     
     buf[11] = 0x03; //NumObjects
     buf[12] = 0x00;
     
     buf[13] = 0x01;
     buf[14] = 0x01;
     buf[15] = 0x07;
     buf[16] = 0x04;
     
     buf[17] = 0x01;
     buf[18] = 0x02;
     buf[19] = 0x00;
     buf[20] = 0x00;
     buf[21] = 0x03;  
     
     buf[22] = 0x02;
     buf[23] = 0x01;
     buf[24] = 0x17;
     buf[25] = 0x04; 
     
     buf[26] = 0x02;
     buf[27] = 0x02;
     buf[28] = 0x17;
     buf[29] = 0x04;    
     
     buf[30] = 0x0A;
     buf[31] = 0x01;
     buf[32] = 0x07;
     buf[33] = 0x04; 
     
     buf[34] = 0x0A;
     buf[35] = 0x02;
     buf[36] = 0x00;
     buf[37] = 0x00;
     buf[38] = 0x03;
     
     return 39;     	
}

/*************************************************************************************/
//  Function:
//    int DNP_SetTime(BYTE *data, int Len)    
//
//  Description:
//        ??????    Synchronize time with Master station
//  Remarks:
//    None
/*************************************************************************************/   
int DNP_SetTime(BYTE *data, int Len)  
{   
    QWORD_VAL msecs;  //64-bit unsigned
    DWORD     secs;   //32-bit unsigned
    BYTE      i;
    
    if(Len<6)
        return 0; 
        
    msecs.Val = 0x00000000;  
       
    for (i=0; i<6; i++)
    {
        msecs.v[i] = data[i];
    }

    dwSNTPSeconds = (DWORD)(msecs.Val/1000);

    WriteUTC2RTC(); //This function is in SNTP.c
    
    return 1;  
}         


/*************************************************************************************/
//  Function:
//    WORD crc_ccitt(BYTE *q, int len)  
//
//  Description:
//        CRC???    
//  Remarks:
//    None
/*************************************************************************************/
//WORD crc_ccitt(BYTE *q, int len)
//{
//    WORD crc = 0;
//
//    while (len-- > 0)
//    {
//       crc = ccitt_table[(crc >> 8 ^ *q++) & 0xff] ^ (crc << 8);
//    }
//    return ~crc
//}

//CRC???
#define POLY16     0x3D65  // 0x13D65
#define CRC_SEED   0xFFFF 

#define P_16        0xA001   
#define P_32        0xEDB88320L   
#define P_CCITT     0x1021   
#define P_DNP       0xA6BC   
#define P_KERMIT    0x8408   
#define P_SICK      0x8005   

/*************************************************************************************/
//  Function:
//    WORD crc16(BYTE *buf, WORD length)  
//
//  Description:
//      ?????Length?buf?CRC?      
//  Remarks:
//    None
/*************************************************************************************/
/***
//WORD crc16(const BYTE *buf, WORD length)
{
  
    unsigned short tmp, short_c;
    WORD crc =0;   
    int i;
    BYTE code;
    for(i=0; i<length; i++) 
    {
        code = buf[i];
        short_c = 0x00ff & (unsigned short) code;   
        tmp =  crc       ^ short_c;   
        crc = (crc >> 8) ^ crc_tab16[ tmp & 0xff ]; 
    }  
   
    return crc;  
}
***/
//WORD CalcCRC(const BYTE* aInput, size_t aLength, const WORD* apTable, unsigned int aStart, BOOL aInvert)
/*************************************************************************************/
//  Function:
//    size_t Getana16data2002(BYTE *buf,size_t bufsize)  
//
//  Description:
//        //??YC Event    
//  Remarks:
//    None
/*************************************************************************************/
WORD CalcCRC(const BYTE* aInput, size_t aLength) //, const WORD* apTable)
{
	unsigned int CRC, index;
	size_t i;
	
	BYTE code;

	CRC = 0x0000;

	for(i = 0; i < aLength; i++) 
	{
		code = aInput[i];
		index = (CRC ^ aInput[i]) & 0xFF;
		CRC = mpCrcTable[index] ^ (CRC >> 8);
	}

	CRC = (~CRC) & 0xFFFF;

        return CRC;
	
}

//PrecomputeCRC(mpCrcTable, 0xA6BC);
//Precomputed CRC lookup table
//aPolynomial: 0xA6BC (from right to left)
/*************************************************************************************/
//  Function:
//    size_t Getana16data2002(BYTE *buf,size_t bufsize)  
//
//  Description:
//        //??YC Event    
//  Remarks:
//    None
/*************************************************************************************/
void InitCrcTable(WORD* apTable, unsigned int aPolynomial)
{
	unsigned int i, j, CRC;

	for(i = 0; i < 256; i++) 
	{
		CRC = i;
		for (j = 0; j < 8; ++j) {
			if(CRC & 0x0001) CRC = (CRC >> 1) ^ aPolynomial;
			else CRC >>= 1;
		}
		apTable[i] = CRC;
	}
}

/*************************************************************************************/
//  Function:
//    size_t Getana16data2002(BYTE *buf,size_t bufsize)  
//
//  Description:
//        //??YC Event    
//  Remarks:
//    None
/*************************************************************************************/
void AddCRC(BYTE * aInput, size_t aLength)
{
	unsigned int crc = CalcCRC(aInput, aLength);

	aInput[aLength] = crc & 0xFF; //set the LSB
	aInput[aLength + 1] = (crc >> 8) & 0xFF; //set the MSB
}

/*************************************************************************************/
//  Function:
//    BOOL IsCorrectCRC(const BYTE *aInput, size_t aLength)  
//
//  Description:
//        To check the CRC in the buffer which has aLength whether it is correct, CRC is located at the last 2 Bytes
//  Remarks:
//    None
/*************************************************************************************/
BOOL IsCorrectCRC(const BYTE *aInput, size_t aLength)
{
     WORD crc;
     BYTE hcrc, lcrc;
     
     crc = CalcCRC(aInput, aLength);
     lcrc = crc & 0xff;    
     hcrc = (crc>>8) & 0xff;
     
     if (lcrc != aInput[aLength] || hcrc != aInput[aLength+1]) 
        return FALSE;
     
     return TRUE;	
}



/**************************************************************************************/
//  Function:
//	void DNPv3TCPServer(void)
//
//  Summary:
//	This function maintains the TCP connection.
// 
//  Description:
//	none
//
//  Precondition:
//	Stack is initialized()
//
//  Parameters:
//      none
/**************************************************************************************/  
void DNPv3TCPServer(void)
{

	static DWORD	Timer;

	static enum _DNPv3State
	{
		SM_HOME = 0,
		SM_SOCKET_OBTAINED,
	} DNPv3TCPState = SM_HOME;
	
	if (DNPv3ServerSocket.Socket == INVALID_SOCKET)
	{
	    DNPv3TCPState = SM_HOME;
	}
	
	switch(DNPv3TCPState)
	{
		case SM_HOME:
			// Connect a socket to the remote TCP server
			DNPv3ServerSocket.Socket = TCPOpen(0, TCP_OPEN_SERVER, dnpCtr.port, TCP_PURPOSE_DNPV3_TCP_SERVER);
			
			if(DNPv3ServerSocket.Socket == INVALID_SOCKET)
				break;

			DNPv3TCPState++;
			Timer = CLOCK;
			//break;

		case SM_SOCKET_OBTAINED:
		       if (DNPv3ServerSocket.IsBuildConnection  ||  (!MACIsLinked())) 
                       {
                                 TCPClose(DNPv3ServerSocket.Socket);
	        		 DNPv3ServerSocket.Socket = INVALID_SOCKET;
                                 DNPv3TCPState = SM_HOME;
                                 DNPv3ServerSocket.IsBuildConnection = FALSE;
                                 break;		
                       } 
		       if(!TCPIsConnected(DNPv3ServerSocket.Socket))
		       {
				break;
		       }

		       Timer = CLOCK;
		       break;
			
		default:
			DNPv3TCPState = SM_HOME;
			break;
	}
}


/**************************************************************************************/
//  Function:
//	void Write_DNPv3_ETH(BYTE *buf, size_t len)
//
//  Summary:
//	Write DNPv3 Buffer data to Ethernet, and send it out.
// 
//  Description:
//	none
//
//  Precondition:
//	Stack is initialized()
//
//  Parameters:
//      buf, len
/**************************************************************************************/ 
void Write_DNPv3_ETH(BYTE *buf, size_t len)
{
     if(!TCPIsConnected(DNPv3ServerSocket.Socket))
     {
     	return;
     }
     if(TCPIsPutReady(DNPv3ServerSocket.Socket) < len)
	return;
	
     TCPPutArray(DNPv3ServerSocket.Socket, buf, len);
}


/*************************************************************************************/
//  Function:
//    void DNP_Get_Frame(void)     
//
//  Description:
//      Getting DNP frame from Ethernet/serial port, the pointer gmRunPort points to the 
//      gloable variable(structure RUN_PORT)
//
//  Parameters:
//      None
//
//  Remarks:
//      The length returned is the application layer data plus the CRC
/*************************************************************************************/
void DNP_RTU_Get_Frame(void)  
{  
     BYTE code;
      
     if(!TCPIsConnected(DNPv3ServerSocket.Socket))
     {
     	return;
     }
     
      while (TCPGet(DNPv3ServerSocket.Socket, &code))       //while(iget>0)  
      {  
           gmRunPort.bufdata[gmRunPort.bufpos++] = code;    
           
           if(gmRunPort.bufpos==1)          
           { 
           	if(gmRunPort.bufdata[0] != DNP_SYSNC1) //0x05
           	     gmRunPort.bufpos=0;  
           } 
           else if (gmRunPort.bufpos==2)  
           {  
           	if(gmRunPort.bufdata[1] != DNP_SYSNC2) //0x64
           	    gmRunPort.bufpos=0;  
           } 
           else if(gmRunPort.bufpos == 10)      
           {     
                 gmRunPort.buflen = DNP_AppDataLen(gmRunPort.bufdata[2] - DNP_MINIMUM_LEN) + 10 ; 
                 
                 if(10 >= gmRunPort.buflen)  //This means no application data
                 {  
                      pdnp.A_IInWord = 0;
                      DNP_RTU_PROCESS_DLINKPacket((DNP_LPDU*)gmRunPort.bufdata, 10); 
                      gmRunPort.bufpos = 0;  //be ready to get next frame.                     
                 }  
           }  
           else if(gmRunPort.bufpos>10 && (gmRunPort.bufpos >= gmRunPort.buflen)) //There is application data
           {       
           	 pdnp.A_IInWord = 0;
           	 DNP_RTU_PROCESS_DLINKPacket((DNP_LPDU*)gmRunPort.bufdata,gmRunPort.bufpos);  
                 gmRunPort.bufpos = 0;     //be ready to get next frame.
           }  
     } //end while() 
}



/*************************************************************************************/
//  Function:
//    void DNP_Main(void)     
//
//  Description:
//    DNPv3/TCP entry
//
//  Parameters:
//      None
//
/*************************************************************************************/
void DNPv3_Task(void)
{
      if (IsResetDNPSocket)
	    {
		     TCPClose(DNPv3ServerSocket.Socket);
		     IsResetDNPSocket = FALSE;
		     DNPv3ServerSocket.Socket = INVALID_SOCKET;
	    }
     
     if (dnpCtr.enable)
     {
     	     if (LINK_IO)
     	           dnpCtr.localControl = TRUE;
     	     else 
     	           dnpCtr.localControl = FALSE;
     	            
     	     DNPv3TCPServer();
     	     
     	     DNP_RTU_Get_Frame();
     	     
     	     //if (pdnp.L_Status != LST_OFFLINE)
     	     {
     	         DNP_RTU_Send_Frame();
     	     }
     	     
     	     //if (!dnpCtr.localControl) 
     	     //{
     	     //	DNP_YK_Execute();
     	     //}

    }
}

#endif


