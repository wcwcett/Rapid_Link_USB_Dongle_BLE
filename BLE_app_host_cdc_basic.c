/*******************************************************************************
Copyright 2016 Microchip Technology Inc. (www.microchip.com)

Licensed under the Apache License, Version 2.0 (the "License");
you may not use this file except in compliance with the License.
You may obtain a copy of the License at

    http://www.apache.org/licenses/LICENSE-2.0

Unless required by applicable law or agreed to in writing, software
distributed under the License is distributed on an "AS IS" BASIS,
WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
See the License for the specific language governing permissions and
limitations under the License.

To request to license the code under the MLA license (www.microchip.com/mla_license), 
please contact mla_licensing@microchip.com
*******************************************************************************/

#include "mcc_generated_files/system.h"
#include "mcc_generated_files/usb/usb.h"
#include "mcc_generated_files/usb/usb_host_cdc.h"
//#include "mcc_generated_files/usb/usb_host_cdc_interface.h"
#include "BLE_app_host_cdc_basic.h"
#include "Flash_read_write.h"
#include "Common.h"
#include <string.h>
#include <stdio.h>

// *****************************************************************************
// *****************************************************************************
// Internal Function Prototypes
// *****************************************************************************
// *****************************************************************************

// *****************************************************************************
// *****************************************************************************
// Macros
// *****************************************************************************
// *****************************************************************************

 //                                 USB                                                             Bluetooth  
//                          <------------->                                                 <--------------->                       
//              ACB-PXR                                     BLE Dongle                                               Andriod/IOS Phone or PC Computer
//                                                PIC MCU <-------------UART2---> BM70 BLE Chip       
//                                                   
//
//                                                                              
//                                                                           
//                                                                        Receive_From_BLE_Data[]
//                                                                       <----------------
//
//                          Sent_To_USB_Data[]
//                          <---------------
//
//                          Receive_From_USB_Data[]
//                          ----------------->         
//                          .................         for big data, receive many times            
//                          Receive_From_USB_Data[]
//                          ----------------->  

//  
//                                                                        Sent_To_BLE_Data[]]
//                                                                        ------------------->
//
//
//

volatile APP_STATE  Message_Process_State;
bool    buttonReleased;
    
uint8_t  Receive_From_BLE_Data[MAX_NO_OF_IN_BYTES];     
uint16_t Receive_From_BLE_Size = 0;  

uint8_t  Sent_To_USB_Data[MAX_NO_OF_IN_BYTES];   
uint16_t Sent_To_USB_Size = 0;
     
uint8_t  Receive_From_USB_Data[MAX_NO_OF_OUT_BYTES];
uint16_t Receive_From_USB_Size;

uint8_t  Sent_To_BLE_Data[USB_RECEIVE_BUFFER_SIZE];
uint16_t Sent_To_BLE_Size = 0;
uint8_t  Sent_To_BLE_Counter = 0 ;
uint16_t Timer1_cnt = 0;

#define DONGLE_INFO_FLASH_ADDR  (APP_FLASH_ADDRESS + NVM_FLASH_SIZE / 4)
#define FIRMWARE_VERSION        0
#define FIRMWARE_REVISION       7

/* 0x7600 - 0x7609 reserved for Dongle*/
#define DONGLE_REG_NUM  4
const uint16_t Dongle_Modbus_Address[DONGLE_REG_NUM]={
    0x7600,     //High word of serial number
    0x7601,     //Low word of serial number
    0x7602,     //Hardware ID
    0x7603,     //Firmware version
};
#define BLE_CONFIG_ADDRESS  0x7609  //Address for dongle to write configuration

union DONGLE_INFO_DATA
{
	uint16_t Dongle_data_buff[sizeof(Dongle_Modbus_Address)/2];
	uint32_t Flash_data_buff[sizeof(Dongle_Modbus_Address)/4];
};
union DONGLE_INFO_DATA Dongle_Info_Data;

void Dongle_Information_Set()
{
    unsigned short Crc = 0;
    uint8_t i=0;
    uint16_t addr = 0, data_tmp = 0, len = 0;
    
    if(Receive_From_BLE_Size != 8)
        return;
    
    addr = Receive_From_BLE_Data[2];
    addr <<= 8;
    addr += Receive_From_BLE_Data[3];
    if((addr < Dongle_Modbus_Address[0]) || (addr > BLE_CONFIG_ADDRESS))
        return;
    
    Crc = Do_CRC(Receive_From_BLE_Data,6);
    if((Crc>>8)!= Receive_From_BLE_Data[6] || (Crc&0xFF)!= Receive_From_BLE_Data[7])
    {
        return;
    }
    
    NVM_PageRead_User_RL(Dongle_Info_Data.Flash_data_buff, sizeof(Dongle_Modbus_Address), DONGLE_INFO_FLASH_ADDR);
    Dongle_Info_Data.Dongle_data_buff[3] = (FIRMWARE_VERSION*256 + FIRMWARE_REVISION);
    if(Receive_From_BLE_Data[1] == 0x03)
    {
        len = Receive_From_BLE_Data[4];
        len <<= 8;
        len += Receive_From_BLE_Data[5];
        if((len > 2) || (len < 1))
            return;
        
        Sent_To_BLE_Data[0] = 0x01;
        Sent_To_BLE_Data[1] = 0x03;
        Sent_To_BLE_Data[2] = len*2;
        Sent_To_BLE_Data[3] = Dongle_Info_Data.Dongle_data_buff[addr-Dongle_Modbus_Address[0]] >> 8;
        Sent_To_BLE_Data[4] = Dongle_Info_Data.Dongle_data_buff[addr-Dongle_Modbus_Address[0]] & 0xFF;
        if(len > 1)
        {
            Sent_To_BLE_Data[5] = Dongle_Info_Data.Dongle_data_buff[addr-Dongle_Modbus_Address[0] + 1] >> 8;
            Sent_To_BLE_Data[6] = Dongle_Info_Data.Dongle_data_buff[addr-Dongle_Modbus_Address[0] + 1] & 0xFF;
            Crc = Do_CRC(Sent_To_BLE_Data,7);
            Sent_To_BLE_Data[7] = Crc >> 8;
            Sent_To_BLE_Data[8] = Crc & 0xFF;
            Sent_To_BLE_Size = 9;
        }
        else
        {
            Crc = Do_CRC(Sent_To_BLE_Data,5);
            Sent_To_BLE_Data[5] = Crc >> 8;
            Sent_To_BLE_Data[6] = Crc & 0xFF;
            Sent_To_BLE_Size = 7;
        }
    }
    else if((Receive_From_BLE_Data[1] == 0x06) && (addr == BLE_CONFIG_ADDRESS))
    {
        /* Init Uart gpio as input, and enter test mode */
        BLE_Uart_Disable();
        LATBbits.LATB7 = 0;
    }
    else if((Receive_From_BLE_Data[1] == 0x06) && (addr != 0x7603))
    {
        for(i=0;i<8;i++)
        {
            Sent_To_BLE_Data[i] = Receive_From_BLE_Data[i];
        }
        Sent_To_BLE_Size = 8;
        data_tmp = Sent_To_BLE_Data[4];
        data_tmp <<= 8;
        data_tmp += Sent_To_BLE_Data[5];
        Dongle_Info_Data.Dongle_data_buff[addr-Dongle_Modbus_Address[0]] = data_tmp;
        NVM_PageWrite_User_RL(Dongle_Info_Data.Flash_data_buff, DONGLE_INFO_FLASH_ADDR);
    }

    Receive_From_BLE_Size = 0;
    Message_Process_State = SENT_TO_UART_BLE;
}
/*********************************************************************
* Function: void APP_HostCDCBasicInitialize(void);
*
* Overview: Initializes the demo code
*
* PreCondition: None
*
* Input: None
*
* Output: None
*
********************************************************************/
void APP_HostCDCBasicInitialize()
{
    Message_Process_State = USB_DEVICE_NOT_CONNECTED;
    
    // Nancy comment out
    //PRINT_ClearScreen();
    buttonReleased = true;
}

/*********************************************************************
* Function: void APP_HostCDCBasicTasks(void);
*
* Overview: Keeps the demo running.
*
* PreCondition: The demo should have been initialized via
*   the APP_HostCDCBasicInitialize()
*
* Input: None
*
* Output: None
*
********************************************************************/    
void APP_HostCDCBasicTasks()
{
    uint8_t errorDriver;
    uint16_t i=0,j=0;
    static uint16_t BLE_Wait_cnt = 0;
    static bool Wait_Flag = 0;

    if(!USBHostCDC_ApiDeviceDetect()) /* true if device is enumerated without error */
    {
        Message_Process_State = USB_DEVICE_NOT_CONNECTED; 
    }

    Dongle_Information_Set();
    
    switch(Message_Process_State)
    {
        case USB_DEVICE_NOT_CONNECTED:
            if(USBHostCDC_ApiDeviceDetect()) /* true if device is enumerated without error */
            {
                Message_Process_State = RECEIVE_FROM_USB_CHECKING;
            }
            break;
            
        case RECEIVE_FROM_UART_BLE:
        {
            if(Receive_From_BLE_Size == 8)
            {
                TMR1_Stop();
                Message_Process_State = SENT_TO_USB;
//                Dongle_Information_Set();
                for(i=0;i<Receive_From_BLE_Size;i++)
                {
                    Sent_To_USB_Data[i + Sent_To_USB_Size] = Receive_From_BLE_Data[i];
                }
                Sent_To_USB_Size += Receive_From_BLE_Size;
                Receive_From_BLE_Size = 0;
                Wait_Flag = 0;
                TMR1_Start();
            }
            /* One modbus frame may be cut into two segments */
            else
            {
                if(Wait_Flag == 0)
                {
                    BLE_Wait_cnt = Timer1_cnt;
                    Wait_Flag = 1;
                }
                if(BLE_Wait_cnt != Timer1_cnt)
                {
                    Receive_From_BLE_Size = 0;
                    Wait_Flag = 0;
                }
            }
        }
        break; 

        case SENT_TO_USB:
            if(USBHostCDC_Api_Send_OUT_Data(Sent_To_USB_Size, Sent_To_USB_Data))
            {
                Message_Process_State = SENT_TO_USB_WAIT;
            }
            break;

        case SENT_TO_USB_WAIT:
            if(USBHostCDC_ApiTransferIsComplete(&errorDriver, &Sent_To_USB_Size))
            {   /* check for error */
                if((errorDriver == USB_SUCCESS) &&
                    (Sent_To_USB_Data != 0))
                {
                    Sent_To_USB_Size = 0; 
                    for(i=0;i<64;i++)
                    {
                        Sent_To_USB_Data[i] = 0x00; 
                    }
                    TMR2_Start();
                    Sent_To_BLE_Size = 0; 
                    Sent_To_BLE_Counter= 0; 
                    Message_Process_State = RECEIVE_FROM_USB_CHECKING;
                }
            }
            break;

        case RECEIVE_FROM_USB_CHECKING:
            if(USBHostCDC_Api_Get_IN_Data(MAX_NO_OF_IN_BYTES, Receive_From_USB_Data))
            {
                Message_Process_State = RECEIVE_FROM_USB_WAIT;
            }
            break;

        case RECEIVE_FROM_USB_WAIT:
            if(USBHostCDC_ApiTransferIsComplete(&errorDriver, &Receive_From_USB_Size))
            {   /* check for error */
                if( (errorDriver == USB_SUCCESS) &&
                    (Receive_From_USB_Size != 0) )
                {    
                    for(i=0;i<Receive_From_USB_Size;i++)
                    {      
                        Sent_To_BLE_Data[Sent_To_BLE_Size++ ] = Receive_From_USB_Data[i];
                        Sent_To_BLE_Counter= 0; 
                    }
                }
                Message_Process_State = RECEIVE_FROM_USB_CHECKING; 
            }
            break;           
            
        case SENT_TO_UART_BLE:
        {
            TMR2_Stop();
            for(j=0;j<Sent_To_BLE_Size;j++)
            {
                while ( UART2_TransmitBufferIsFull()  )
                {               }
                UART2_Write(Sent_To_BLE_Data[j]);  
            }
            Message_Process_State = RECEIVE_FROM_USB_CHECKING;
        }
        break;
        
        #if 0        
        case DEBBUG_UART_TEST:
        {
            Sent_To_USB_Data[Sent_To_USB_Size++]=0xFF;
            for(i=0;i<Sent_To_USB_Size;i++)
            {
                while ( UART2_TransmitBufferIsFull()  )
                {               }
                UART2_Write(Sent_To_USB_Data[i]);
            }
            
            Sent_To_USB_Size = 0; 
            for(i=0;i<64;i++)
            {
                Sent_To_USB_Data[i] = 0x00; 
            }
            Message_Process_State = RECEIVE_FROM_UART_BLE;
        }
        break;
#endif
            
        default:
            break;
    }
}

    

/*********************************************************************
* Function: bool APP_HostCDCBasicEventHandler( uint8_t address, USB_EVENT event, void *data, uint32_t size );
*
* Overview: Handles USB events for the USB host CDC demo
*
* PreCondition: None
*
* Input: uint8_t - address of the device causing the event
*        USB_EVENT - the event that occurred
*        void* - data associated with the event
*        uint32_t - size of the data for the event
*
* Output: None
*
********************************************************************/
bool APP_HostCDCBasicEventHandler( uint8_t address, USB_EVENT event, void *data, uint32_t size )
{
    switch((int)event)
    {
        case EVENT_CDC_ATTACH:
            //SYSTEM_Initialize(SYSTEM_STATE_USB_HOST_CDC_BASIC);
            return true;
            
        case EVENT_CDC_NONE:
        case EVENT_CDC_COMM_READ_DONE:
        case EVENT_CDC_COMM_WRITE_DONE:
        case EVENT_CDC_DATA_READ_DONE:
        case EVENT_CDC_DATA_WRITE_DONE:
        case EVENT_CDC_RESET:
        case EVENT_CDC_NAK_TIMEOUT:
            return true;
            break;
    }

    return false;
}


