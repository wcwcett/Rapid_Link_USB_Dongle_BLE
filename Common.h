/* ************************************************************************** */
/** Descriptive File Name

  @Company
    Company Name

  @File Name
    filename.h

  @Summary
    Brief description of the file.

  @Description
    Describe the purpose of this file.
 */
/* ************************************************************************** */

#ifndef _COMMON_H    /* Guard against multiple inclusion */
#define _COMMON_H


/* ************************************************************************** */
/* ************************************************************************** */
/* Section: Included Files                                                    */
/* ************************************************************************** */
/* ************************************************************************** */

/* This section lists the other files that are included in this file.
 */

/* TODO:  Include other files here if needed. */
#include <xc.h>
#include <stdbool.h>

/* Provide C++ Compatibility */
#ifdef __cplusplus
extern "C" {
#endif


    /* ************************************************************************** */
    /* ************************************************************************** */
    /* Section: Constants                                                         */
    /* ************************************************************************** */
    /* ************************************************************************** */

    /*  A brief description of a section can be given directly below the section
        banner.
     */


    /* ************************************************************************** */
    /** Descriptive Constant Name

      @Summary
        Brief one-line summary of the constant.
    
      @Description
        Full description, explaining the purpose and usage of the constant.
        <p>
        Additional description in consecutive paragraphs separated by HTML 
        paragraph breaks, as necessary.
        <p>
        Type "JavaDoc" in the "How Do I?" IDE toolbar for more information on tags.
    
      @Remarks
        Any additional remarks
     */
#define EXAMPLE_CONSTANT 0
    
#define     MAX_NO_OF_IN_BYTES          128
#define     MAX_NO_OF_OUT_BYTES         128
#define     USB_RECEIVE_BUFFER_SIZE     15000

 typedef enum _APP_STATE
{
    USB_DEVICE_NOT_CONNECTED,
            
    RECEIVE_FROM_UART_BLE, 
            
    SENT_TO_UART_BLE,
            
    SENT_TO_USB,
            
    SENT_TO_USB_WAIT,
            
    RECEIVE_FROM_USB_CHECKING,
            
    RECEIVE_FROM_USB_WAIT,
    
    ERROR_REPORTED      /* need to add application states for data interface */
} APP_STATE;




 typedef enum _FLAH_RW_STATE
{
    USB_NOT_CONNECTED,
            
    RECEIVE_FROM_CMD,

	REPLY_TO_CMD,
            
    SENT_USB,
            
    SENT_USB_WAIT,
            
    RECEIVE_USB_CHECKING,
            
    RECEIVE_USB_WAIT,
    
    ERROR_REPORT      /* need to add application states for data interface */
    
} FLAH_RW_STATE;


 typedef enum _PARA_RW_STATE
{
    
    PARA_RW_IDLE,
		
	PARA_RW_WRITING_TO_FLASH,

	PARA_RW_READING_FROM_FLASH,

    PARA_RW_WRITING_TO_USB,
    
} PARA_RW_STATE;

 

 typedef enum _SYSTEM_STATE
{
    
    SYSTEM_IDLE,
		
    SYSTEM_PARA_READING_OP_FROM_RL,
    
    SYSTEM_PARA_READING_OP_DATA_TO_FLASH,

	SYSTEM_PARA_READING_SUCCESS,
	
	SYSTEM_PARA_READING_ERROR,

	SYSTEM_PARA_WRITING_OP_DATA_FROM_FLASH,

	SYSTEM_PARA_WRITING_OP_TO_RL,

	SYSTEM_PARA_WRITING_SUCCESS,

	SYSTEM_PARA_WRITING_ERROR,
    
} SYSTEM_STATE;



typedef enum _KEY_STATE
{
    
    NO_KEY,
		
    READING_KEY,  

	WRITING_KEY,
    
} KEY_STATE;

typedef struct _SYS_KEY
{
   uint8_t Reading_timer;
   uint8_t Writing_timer;
   uint8_t Timer_threshhold_reset;
   uint8_t Timer_threshhold_act;
   KEY_STATE Key_state;
}SYS_KEY;

typedef enum _LED_STATE
{
    
    OFF,
		
	ALWAYS_ON,
		
    SLOW_BLINK,

	FAST_BLINK,
    
} LED_STATE;


extern SYSTEM_STATE Sys_state;
extern volatile APP_STATE  Message_Process_State;




extern uint8_t Receive_From_BLE_Data[MAX_NO_OF_IN_BYTES];     
extern uint16_t Receive_From_BLE_Size ;
extern uint16_t Timer1_cnt;
extern uint8_t Sent_To_BLE_Counter;

extern 	void System_Reading_Success(void);
extern 	void System_Writing_Success(void);
extern 	void System_Reading_Error(void)	;
extern 	void System_Writing_Error(void);
extern 	void System_Writing_Op_Data_From_Flash(void);
extern 	void System_Writing_Op_Data_to_RL(void);
extern 	void System_Reading_Op_From_RL(void);
extern 	void System_Reading_Op_Data_To_Flash(void);
extern 	void KeyScan(void);
extern 	void LedStatusChange(void);


    // *****************************************************************************
    // *****************************************************************************
    // Section: Data Types
    // *****************************************************************************
    // *****************************************************************************

    /*  A brief description of a section can be given directly below the section
        banner.
     */


    // *****************************************************************************

    /** Descriptive Data Type Name

      @Summary
        Brief one-line summary of the data type.
    
      @Description
        Full description, explaining the purpose and usage of the data type.
        <p>
        Additional description in consecutive paragraphs separated by HTML 
        paragraph breaks, as necessary.
        <p>
        Type "JavaDoc" in the "How Do I?" IDE toolbar for more information on tags.

      @Remarks
        Any additional remarks
        <p>
        Describe enumeration elements and structure and union members above each 
        element or member.
     */



    // *****************************************************************************
    // *****************************************************************************
    // Section: Interface Functions
    // *****************************************************************************
    // *****************************************************************************

    /*  A brief description of a section can be given directly below the section
        banner.
     */

    // *****************************************************************************
    /**
      @Function
        int ExampleFunctionName ( int param1, int param2 ) 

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
   // int ExampleFunction(int param1, int param2);


    /* Provide C++ Compatibility */
#ifdef __cplusplus
}
#endif

#endif /* _EXAMPLE_FILE_NAME_H */

/* *****************************************************************************
 End of File
 */
