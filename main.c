/**
  Generated main.c file from MPLAB Code Configurator

  @Company
    Microchip Technology Inc.

  @File Name
    main.c

  @Summary
    This is the generated main.c using PIC24 / dsPIC33 / PIC32MM MCUs.

  @Description
    This source file provides main entry point for system intialization and application code development.
    Generation Information :
        Product Revision  :  PIC24 / dsPIC33 / PIC32MM MCUs - 1.75.1
        Device            :  PIC32MM0256GPM028
    The generated drivers are tested against the following:
        Compiler          :  XC16 v1.35
        MPLAB 	          :  MPLAB X v5.05
*/

/*
    (c) 2016 Microchip Technology Inc. and its subsidiaries. You may use this
    software and any derivatives exclusively with Microchip products.

    THIS SOFTWARE IS SUPPLIED BY MICROCHIP "AS IS". NO WARRANTIES, WHETHER
    EXPRESS, IMPLIED OR STATUTORY, APPLY TO THIS SOFTWARE, INCLUDING ANY IMPLIED
    WARRANTIES OF NON-INFRINGEMENT, MERCHANTABILITY, AND FITNESS FOR A
    PARTICULAR PURPOSE, OR ITS INTERACTION WITH MICROCHIP PRODUCTS, COMBINATION
    WITH ANY OTHER PRODUCTS, OR USE IN ANY APPLICATION.

    IN NO EVENT WILL MICROCHIP BE LIABLE FOR ANY INDIRECT, SPECIAL, PUNITIVE,
    INCIDENTAL OR CONSEQUENTIAL LOSS, DAMAGE, COST OR EXPENSE OF ANY KIND
    WHATSOEVER RELATED TO THE SOFTWARE, HOWEVER CAUSED, EVEN IF MICROCHIP HAS
    BEEN ADVISED OF THE POSSIBILITY OR THE DAMAGES ARE FORESEEABLE. TO THE
    FULLEST EXTENT ALLOWED BY LAW, MICROCHIP'S TOTAL LIABILITY ON ALL CLAIMS IN
    ANY WAY RELATED TO THIS SOFTWARE WILL NOT EXCEED THE AMOUNT OF FEES, IF ANY,
    THAT YOU HAVE PAID DIRECTLY TO MICROCHIP FOR THIS SOFTWARE.

    MICROCHIP PROVIDES THIS SOFTWARE CONDITIONALLY UPON YOUR ACCEPTANCE OF THESE
    TERMS.
*/

/**
  Section: Included Files
*/
//#include <stdbool.h>
//#include <stdint.h>

#include "mcc_generated_files/system.h"
#include "mcc_generated_files/usb/usb.h"
#include "BLE_app_host_cdc_basic.h"
#include "Common.h"
#include "flash_read_write.h"
#include <string.h>
#include "modbus_data_base.h"
#include "mcc_generated_files/pin_manager.h"
/*
                         Main application
 */
 
void BLE_Dongle_Name_Write()
{
    
    // change BLE Dongle Name as below format:
    // start   Length(H)    Length(L)   OP code Paramerter                  Checksum
    //   0          1           2          3        4 to n                      5
    //  0xAA    0x00        0xXX        0x08      0x00 + Device name          value

    uint8_t Write_BLE_Name_Message[15];
    uint8_t BLE_Name_String[] = "Nancy";
    
   uint8_t message_length = 0;    
    uint8_t checksum = 0,index = 0; 
    
    Write_BLE_Name_Message[message_length++] = 0xAA;
    Write_BLE_Name_Message[message_length++] = 0x00;
    Write_BLE_Name_Message[message_length++] = strlen(BLE_Name_String);
    Write_BLE_Name_Message[message_length++] = 0x08;
    
    Write_BLE_Name_Message[message_length++] = 0x00;
    for(index=0;index<strlen(BLE_Name_String);index++)
    {
        Write_BLE_Name_Message[message_length++] = BLE_Name_String[index];
    }
    
    for(index=1;index<message_length;index++)
    {
        checksum += Write_BLE_Name_Message[index];
    }
    checksum = ~checksum;
    checksum += 1; 
            
    Write_BLE_Name_Message[message_length++] = checksum;
    
    for(index=0;index<message_length;index++)
    {                             
        while ( UART2_TransmitBufferIsFull()  )
        {               }
        UART2_Write(Write_BLE_Name_Message[index]);  
    }
}
//   uint8_t key_value0,key_value1=0; 
int main(void)
{
    int m,n; 
    // initialize the device
    SYSTEM_Initialize();
    NVM_Initialize();
	Flash_Data_Init();
    LATBbits.LATB7 = 1;
    //populate_buffer();

    NVM_CallbackInit();
    //NVM_PageErase_User();
    //NVM_PageWrite_User();
    //NVM_PageRead_User();
    
    //Initialize the stack
    USBHostInit(0);
    APP_HostCDCBasicInitialize();
//    LED1_PIN_SetHigh();
//    LED2_PIN_SetHigh();
//LATBSET = (1 << 9);
//LATCSET = (1 << 9);
    TMR2_Stop();
    Sys_state = SYSTEM_IDLE;
//    LATBbits.LATB7 = 1;
    
//    BLE_Dongle_Name_Write();
//    while(1)
//    {
//        BLE_Dongle_Name_Write();
//    }
    while(1)
    {     
        USBHostTasks();
        //USBHostCDCTasks(); 
        KeyScan();
		
        LedStatusChange();
       
        switch(Sys_state)
        {
            case SYSTEM_IDLE:
		   	    APP_HostCDCBasicTasks();
		   	    break;
			  
            case SYSTEM_PARA_READING_OP_FROM_RL:
                TMR2_Stop();
		      	System_Reading_Op_From_RL();
		   	    break;
                
            case SYSTEM_PARA_READING_OP_DATA_TO_FLASH:
                TMR2_Stop();
		      	System_Reading_Op_Data_To_Flash();
		   	    break;

			case SYSTEM_PARA_READING_SUCCESS:
				System_Reading_Success();
                APP_HostCDCBasicTasks();
		   	    break;

			case SYSTEM_PARA_READING_ERROR:
				System_Reading_Error();
                APP_HostCDCBasicTasks();
		   	    break;

            case SYSTEM_PARA_WRITING_OP_DATA_FROM_FLASH:
                TMR2_Stop();
		   	    System_Writing_Op_Data_From_Flash();
		   	    break;
				
			case SYSTEM_PARA_WRITING_OP_TO_RL:
                TMR2_Stop();
                Rapidlink_Type_Read();
                /* Do not write data in different tpyes of Rapidlink */
                if(Type_Now != Type_Before)
                {
                    Sys_state = SYSTEM_PARA_WRITING_ERROR;
                }
                else
                {
                    System_Writing_Op_Data_to_RL();
                }
				break;

            case SYSTEM_PARA_WRITING_SUCCESS:
		   	    System_Writing_Success();
                APP_HostCDCBasicTasks();
		   	    break;

            case SYSTEM_PARA_WRITING_ERROR:
		   	    System_Writing_Error();
                APP_HostCDCBasicTasks();
		   	    break;
			default:
				break;
		}
    }//end while
 
}
/**
 End of File
*/

