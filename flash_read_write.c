/* ************************************************************************** */
/** Descriptive File Name

  @Company
    Company Name

  @File Name
    filename.c

  @Summary
    Brief description of the file.

  @Description
    Describe the purpose of this file.
 */
/* ************************************************************************** */

/* ************************************************************************** */
/* ************************************************************************** */
/* Section: Included Files                                                    */
/* ************************************************************************** */
/* ************************************************************************** */

/* This section lists the other files that are included in this file.
 */

/* TODO:  Include other files here if needed. */


/* ************************************************************************** */
/* ************************************************************************** */
/* Section: File Scope or Global Data                                         */
/* ************************************************************************** */
/* ************************************************************************** */

/*  A brief description of a section can be given directly below the section
    banner.
 */

/* ************************************************************************** */
/** Descriptive Data Item Name

  @Summary
    Brief one-line summary of the data item.
    
  @Description
    Full description, explaining the purpose and usage of data item.
    <p>
    Additional description in consecutive paragraphs separated by HTML 
    paragraph breaks, as necessary.
    <p>
    Type "JavaDoc" in the "How Do I?" IDE toolbar for more information on tags.
    
  @Remarks
    Any additional remarks
 */
//int global_data;


#include "mcc_generated_files/system.h"
#include "mcc_generated_files/usb/usb.h"
#include "mcc_generated_files/usb/usb_host_cdc.h"
#include "mcc_generated_files/pin_manager.h"
//#include "mcc_generated_files/usb/usb_host_cdc_interface.h"
#include "BLE_app_host_cdc_basic.h"
#include "Common.h"
#include <string.h>
#include <stdio.h>
#include "Flash_read_write.h"
#include "modbus_data_base.h"


volatile FLAH_RW_STATE  Flash_Process_State = USB_NOT_CONNECTED;
volatile PARA_RW_STATE  Para_Process_State =  PARA_RW_IDLE;

#define     MAX_OF_IN_BYTES          10
#define     MAX_OF_OUT_BYTES         10
    
uint8_t  Receive_From_Flash_Cmd_Data[MAX_OF_IN_BYTES];     
uint16_t Receive_From_Flash_Cmd_Size = 0;  

//uint8_t  Flash_Sent_To_USB_Data[MAX_OF_OUT_BYTES];   
//uint16_t Flash_Sent_To_USB_Size = 0;
     
uint8_t  Flash_Receive_From_USB_Data[MAX_OF_OUT_BYTES];
uint16_t Flash_Receive_From_USB_Size  = 0 ;

uint8_t Write_Retry_cnt = 0;
uint8_t Read_Retry_cnt = 0;

#define RETRY_CNT_READ 10
#define RETRY_CNT_WRITE 10
#define WRITE_WAIT_TIMEOUT 10000
#define READ_WAIT_TIMEOUT  10000
//#define ADD_REG_LENGTH   sizeof(modbus_reg_addr[]) //986

/* ************************************************************************** */
/* ************************************************************************** */
// Section: Local Functions                                                   */
/* ************************************************************************** */
/* ************************************************************************** */

/*  A brief description of a section can be given directly below the section
    banner.
 */

/* ************************************************************************** */

/** 
  @Function
    int ExampleLocalFunctionName ( int param1, int param2 ) 

  @Summary
    Brief one-line description of the function.

  @Description
    Full description, explaining the purpose and usage of the function.
    <p>
    Additional description in consecutive paragraphs separated by HTML 
    paragraph breaks, as necessary.
    <p>
    Type "JavaDoc" in the "How Do I?" IDE toolbar for more information on tags.

  @Precondition
    List and describe any required preconditions. If there are no preconditions,
    enter "None."

  @Parameters
    @param param1 Describe the first parameter to the function.
    
    @param param2 Describe the second parameter to the function.

  @Returns
    List (if feasible) and describe the return values of the function.
    <ul>
      <li>1   Indicates an error occurred
      <li>0   Indicates an error did not occur
    </ul>

  @Remarks
    Describe any special behavior not described above.
    <p>
    Any additional remarks.

  @Example
    @code
    if(ExampleFunctionName(1, 2) == 0)
    {
        return 3;
    }
 */

void Dongle_Read_RL_Data(void)
{
    uint8_t errorDriver = 0;
    uint16_t i=0,j=0;
    static uint16_t read_wait_cnt=0;
    static uint16_t read_timer_cnt_defore = 0;

    if(!USBHostCDC_ApiDeviceDetect()) /* true if device is enumerated without error */
    {
        Flash_Process_State = USB_NOT_CONNECTED; 
    }

    switch(Flash_Process_State)
    {
        case USB_NOT_CONNECTED:
            if(USBHostCDC_ApiDeviceDetect()) /* true if device is enumerated without error */
            {
                //Message_Process_State = RECEIVE_USB_CHECKING;
                Flash_Process_State = RECEIVE_FROM_CMD;
            }
            break;

        case RECEIVE_FROM_CMD:
        {  
            read_wait_cnt = 0;
            if(Modbus_Read_Data_Cmd_Pack() == 1)//finished
            {
                for(i=0;i<MAX_OF_OUT_BYTES;i++)
                    Flash_Receive_From_USB_Data[i] = 0;

                Sys_state = SYSTEM_PARA_READING_OP_DATA_TO_FLASH;
            }
            else
            {		   
                Flash_Process_State = SENT_USB;
            }
        }
        break; 

        case SENT_USB:
            if((Timer1_cnt%4 == 0) && (Timer1_cnt != read_timer_cnt_defore)) //delay 32ms for every read cmd
            {
                read_timer_cnt_defore = Timer1_cnt;
                if(USBHostCDC_Api_Send_OUT_Data(Receive_From_Flash_Cmd_Size, Receive_From_Flash_Cmd_Data))
                {
                    Flash_Process_State = SENT_USB_WAIT;				 
                }
            }
            break;

        case SENT_USB_WAIT:
            if(USBHostCDC_ApiTransferIsComplete(&errorDriver, &Receive_From_Flash_Cmd_Size))
            {	/* check for error */
                if( (errorDriver == USB_SUCCESS) &&
                    (Receive_From_Flash_Cmd_Size != 0) )
                {	   
                     Receive_From_Flash_Cmd_Size = 0;
                    Flash_Process_State = RECEIVE_USB_CHECKING;
                }																		
            }
            break;

        case RECEIVE_USB_CHECKING:
            if(USBHostCDC_Api_Get_IN_Data(MAX_OF_IN_BYTES, Flash_Receive_From_USB_Data))
            {
                Flash_Process_State = RECEIVE_USB_WAIT;
            }
            break;

        case RECEIVE_USB_WAIT:
            if(USBHostCDC_ApiTransferIsComplete(&errorDriver, &Flash_Receive_From_USB_Size))
            {	/* check for error */
                if( (errorDriver == USB_SUCCESS) &&
                    (Flash_Receive_From_USB_Size != 0) )
                {	 
                     Flash_Process_State = REPLY_TO_CMD;
                }
                else //If error occured while receiving, try again
                {
                    Read_Retry_cnt ++;
                    Flash_Process_State = RECEIVE_FROM_CMD;
                    if( Read_Retry_cnt >= RETRY_CNT_READ)
                    {
                        addr_cnt = 0;
                        Sys_state = SYSTEM_PARA_READING_ERROR;
                        Flash_Process_State = RECEIVE_FROM_CMD;
                        Flash_Data_Init();
                    }
                }
            }
            else //If timeout, try aggain
            {
                read_wait_cnt ++;
                if(read_wait_cnt > READ_WAIT_TIMEOUT)
                {
                    Flash_Process_State = RECEIVE_FROM_CMD;
                    Read_Retry_cnt ++;
                }
            }
            break;			 

        case REPLY_TO_CMD:
        {			 
            if(Modbus_Read_Data_Result_UnPack() == 0)// successful
            {
                Flash_Process_State = RECEIVE_FROM_CMD;
                Read_Retry_cnt = 0;
            }
            else
            {
                Read_Retry_cnt ++;
                Flash_Process_State = RECEIVE_FROM_CMD;
                if( Read_Retry_cnt>= RETRY_CNT_READ)
                {
                    addr_cnt = 0;
                    Sys_state = SYSTEM_PARA_READING_ERROR;
                    Flash_Process_State = RECEIVE_USB_CHECKING;
                }
            }
        }
        break;
        default:
            break;
    }
}


void Dongle_Read_RL_Data_To_Flash()
{
    uint16_t Checksum = 0;
	uint16_t *Data_addr = NULL;
	uint16_t Data_num = 0;
    uint32_t *writePtr = NULL;

	Data_addr = (Flash_Data_Buff.Flash_stc_data.Data_buff);
	Data_num = Get_sizeof_addr();
		
	Flash_Data_Buff.Flash_stc_data.Data_size = addr_cnt;
	Flash_Data_Buff.Flash_stc_data.Data_size_un = ~addr_cnt;
	
	Checksum = Checksum8_16(Data_addr,Data_num);
	
	Flash_Data_Buff.Flash_stc_data.Check_sum = Checksum;
	Flash_Data_Buff.Flash_stc_data.Check_sum_un = ~Checksum;
	
	NVM_CallbackInit();
	writePtr = (Flash_Data_Buff.DataBuff);
	NVM_PageWrite_User_RL(writePtr, APP_FLASH_ADDRESS);
	
	Sys_state = SYSTEM_PARA_READING_SUCCESS;
}


void Dongle_Read_Flash_Data()
{
	uint32_t *Data_addr = NULL;
	uint32_t Length = 0;
	uint16_t Checksum = 0,Checksum_un = 0;
	uint16_t Data_num = 0;
    uint8_t i=0;
	uint16_t  Addr_length = Get_sizeof_addr();
	Data_addr = (Flash_Data_Buff.DataBuff);
	Length = sizeof(Flash_Data_Buff.DataBuff);
    
	Flash_Data_Init();
	NVM_CallbackInit();
	NVM_PageRead_User_RL(Data_addr,Length, APP_FLASH_ADDRESS);

    Data_num = Addr_length;
    Checksum = Checksum8_16(Flash_Data_Buff.Flash_stc_data.Data_buff,Data_num);
    Checksum_un = ~Checksum;
    if((Flash_Data_Buff.Flash_stc_data.Check_sum != Checksum) || (Flash_Data_Buff.Flash_stc_data.Check_sum_un != Checksum_un))
    {
        Sys_state = SYSTEM_PARA_WRITING_ERROR;
    }
    else
    {
        Sys_state = SYSTEM_PARA_WRITING_OP_TO_RL;
    }
}

void Dongle_Write_Data_tom_RL(void)
{
    static uint16_t write_wait_cnt = 0;
    static uint16_t write_timer_cnt_before = 0;
    uint8_t errorDriver = 0;
    uint16_t i=0,j=0;	   

    if(!USBHostCDC_ApiDeviceDetect()) /* true if device is enumerated without error */
    {
        Flash_Process_State = USB_NOT_CONNECTED; 
    }

    switch(Flash_Process_State)
    {
        case USB_NOT_CONNECTED:
            if(USBHostCDC_ApiDeviceDetect()) /* true if device is enumerated without error */
            {
                Flash_Process_State = RECEIVE_FROM_CMD;
            }
            break;

        case RECEIVE_FROM_CMD:
        {  
            write_wait_cnt = 0;
            if(Modbus_Write_Data_Cmd_Pack() == 1)//finished
            {
                Sys_state = SYSTEM_PARA_WRITING_SUCCESS;
                Flash_Data_Init();
            }
            else
            {
                Flash_Process_State = SENT_USB;				
            }
        }
        break; 

        case SENT_USB:
            if((Timer1_cnt%10 == 0) && (Timer1_cnt != write_timer_cnt_before)) // delay 80ms for every write cmd
            {
                write_timer_cnt_before = Timer1_cnt;
                if(USBHostCDC_Api_Send_OUT_Data(Receive_From_Flash_Cmd_Size, Receive_From_Flash_Cmd_Data))
                {
                    Flash_Process_State = SENT_USB_WAIT;				 
                }
            }
            break;

        case SENT_USB_WAIT:
            if(USBHostCDC_ApiTransferIsComplete(&errorDriver, &Receive_From_Flash_Cmd_Size))
            {	/* check for error */
                if((errorDriver == USB_SUCCESS) &&
                    (Receive_From_Flash_Cmd_Size != 0))
                {	   
                     Receive_From_Flash_Cmd_Size = 0;
                    Flash_Process_State = RECEIVE_USB_CHECKING;
                }
                else
                {
                    Write_Retry_cnt ++;
                    Flash_Process_State = RECEIVE_FROM_CMD;
                    if(Write_Retry_cnt >= RETRY_CNT_WRITE)
                    {
                        addr_cnt = 0;
                        Sys_state = SYSTEM_PARA_WRITING_ERROR;
                        Flash_Process_State = RECEIVE_FROM_CMD;
                        Flash_Data_Init();
                    }
                }
            }
            break;

        case RECEIVE_USB_CHECKING:
            if(USBHostCDC_Api_Get_IN_Data(MAX_OF_IN_BYTES, Flash_Receive_From_USB_Data))
            {
                Flash_Process_State = RECEIVE_USB_WAIT;
            }
            break;

        case RECEIVE_USB_WAIT:
            if(USBHostCDC_ApiTransferIsComplete(&errorDriver, &Flash_Receive_From_USB_Size))
            {	/* check for error */
                if((errorDriver == USB_SUCCESS) &&
                    (Flash_Receive_From_USB_Size != 0))
                {	 
                     Flash_Process_State = REPLY_TO_CMD;
                     write_wait_cnt = 0;
                }
                else //If error occured while reveiving, try again
                {
                    Write_Retry_cnt ++;
                    Flash_Process_State = RECEIVE_FROM_CMD;
                    if( Write_Retry_cnt>= RETRY_CNT_WRITE)
                    {
                        addr_cnt = 0;
                        Sys_state = SYSTEM_PARA_WRITING_ERROR;
                        Flash_Process_State = RECEIVE_FROM_CMD;
                        Flash_Data_Init();
                    }
                }
            }
            else // If tmieout, try again
            {
                write_wait_cnt ++;
                if(write_wait_cnt > WRITE_WAIT_TIMEOUT)
                {
                    Flash_Process_State = RECEIVE_FROM_CMD;
                    Write_Retry_cnt ++;
                }
            }
            break;			 

        case REPLY_TO_CMD:
        {			 
            if(Modbus_Write_Data_Result_UnPack() == 0)// successful
            {
                Flash_Process_State = RECEIVE_FROM_CMD;
                Write_Retry_cnt = 0;
            }
            else
            {
                Write_Retry_cnt ++;
                Flash_Process_State = RECEIVE_FROM_CMD;
                if( Write_Retry_cnt>= RETRY_CNT_WRITE)
                {
                    addr_cnt = 0;
                    Sys_state = SYSTEM_PARA_WRITING_ERROR;
                    Flash_Process_State = RECEIVE_FROM_CMD;
                }
            }
        }
        break;
        default:
            break;
    }
}


void Rapidlink_Type_Read()
{
    static bool Type_Compare_Flag = 0;
    
    if(Type_Compare_Flag == 1)
        return;

    if((Flash_Data_Buff.Flash_stc_data.Data_buff[Get_sizeof_addr()-1] == 0) || (Flash_Data_Buff.Flash_stc_data.Data_buff[Get_sizeof_addr()-1] == 4))
        Type_Before = PN_TYPE;
    else
        Type_Before = ASI_TYPE;

    addr_cnt = Get_sizeof_addr() - 1;
    while((Flash_Process_State != REPLY_TO_CMD) && (Read_Retry_cnt < RETRY_CNT_READ))
    {
        Dongle_Read_RL_Data();
    }
    Flash_Process_State = RECEIVE_FROM_CMD;
    addr_cnt = 0;
    
    if((Flash_Receive_From_USB_Data[4] == 0) || (Flash_Receive_From_USB_Data[4] == 4))
        Type_Now = PN_TYPE;
    else
        Type_Now = ASI_TYPE;
     
    Type_Compare_Flag = 1;
}

/* ************************************************************************** */
/* ************************************************************************** */
// Section: Interface Functions                                               */
/* ************************************************************************** */
/* ************************************************************************** */

/*  A brief description of a section can be given directly below the section
    banner.
 */

// *****************************************************************************

/** 
  @Function
    int ExampleInterfaceFunctionName ( int param1, int param2 ) 

  @Summary
    Brief one-line description of the function.

  @Remarks
    Refer to the example_file.h interface header for function usage details.
 */


/* *****************************************************************************
 End of File
 */
