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
#include <xc.h>
#include "Common.h"
#include "Flash_read_write.h"
#include "mcc_generated_files/pin_manager.h"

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

#define PIN_READING_PRESSED  (1)
#define PIN_WRITING_PRESSED  (0)

#define LED_PIN_ON  (1)
#define LED_PIN_OFF (0)
#define LED_PIN_TOGGLE (2)



SYSTEM_STATE Sys_state = SYSTEM_IDLE;
SYS_KEY Sys_Key;
LED_STATE Led_state;
uint8_t led_cnt = 0;


typedef void (*TMR1_CALLBACK)(uint32_t status, uintptr_t context);

// *****************************************************************************

typedef struct
{
    /*TMR1 callback function happens on Period match*/
    TMR1_CALLBACK callback_fn;
    /* - Client data (Event Context) that will be passed to callback */
    uintptr_t context;

}TMR1_TIMER_OBJECT;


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



void System_Reading_Success(void)
{

}

void System_Writing_Success(void)
{
    
}


void System_Reading_Error(void)
{
//	TMR1_Start();
}

void System_Writing_Error(void)
{
//	TMR1_Start();
    static uint16_t led_delay=0;
    if(led_delay == 0)
    {
        LED1_PIN_SetLow();
        LED2_PIN_SetLow();
    }
    else
    {
        led_delay ++;
        if(led_delay%5000 == 0)
        {
            LED1_PIN_Toggle();
            LED2_PIN_Toggle();
        }
    }
}

void System_Writing_Op_Data_From_Flash(void)
{
//	TMR1_Stop();
	Write_Retry_cnt = 0;
	Dongle_Read_Flash_Data();
}

void System_Writing_Op_Data_to_RL(void)
{
//	TMR1_Stop();
	Dongle_Write_Data_tom_RL();
}



void System_Reading_Op_From_RL(void)
{
//   	TMR1_Stop();
	Read_Retry_cnt = 0;
	Dongle_Read_RL_Data();
}


void System_Reading_Op_Data_To_Flash(void)
{
	Dongle_Read_RL_Data_To_Flash();
}


//------------------------------------//
//
void LedInit(void)
{
	Led_state = OFF;
}
void LedStatusChange(void)
{
    static uint32_t count = 0;
    
    count++;
    switch(Sys_state)
    {
        case SYSTEM_PARA_READING_OP_FROM_RL:
            if(count%5000 == 0)
            {
                LED1_PIN_Toggle();
                LED2_PIN_SetLow();
            }
            break;
        case SYSTEM_PARA_READING_OP_DATA_TO_FLASH:
            if(count%5000 == 0)
            {
                LED1_PIN_Toggle();
                LED2_PIN_SetLow();
            }
            break;
        case SYSTEM_PARA_WRITING_OP_TO_RL:
            if(count%5000 == 0)
            {
                LED2_PIN_Toggle();
                LED1_PIN_SetLow();
            }
            break;
        case SYSTEM_PARA_WRITING_OP_DATA_FROM_FLASH:
            if(count%5000 == 0)
            {
                LED2_PIN_Toggle();
                LED1_PIN_SetLow();
            }
            break;
        case SYSTEM_PARA_READING_SUCCESS:
            LED1_PIN_SetHigh();
            break;
        case SYSTEM_PARA_WRITING_SUCCESS:
            LED2_PIN_SetHigh();
            break;
        case SYSTEM_PARA_READING_ERROR:
            if(count%30000 < 15000)
            {
                LED2_PIN_SetLow();
                LED1_PIN_SetHigh();
            }
            else
            {
                LED2_PIN_SetHigh();
                LED1_PIN_SetLow();
            }
            break;
        case SYSTEM_PARA_WRITING_ERROR:
            if(count%30000 < 15000)
            {
                LED2_PIN_SetLow();
                LED1_PIN_SetHigh();
            }
            else
            {
                LED2_PIN_SetHigh();
                LED1_PIN_SetLow();
            }
            break;
        default:
        {
            LED2_PIN_SetLow();
            LED1_PIN_SetLow();
        }
    }
#if 0
   switch(Sys_state)
  {

	case SYSTEM_PARA_READING_OP_FROM_RL:
    case SYSTEM_PARA_READING_OP_DATA_TO_FLASH:
    case SYSTEM_PARA_WRITING_OP_DATA_FROM_FLASH:
	case SYSTEM_PARA_WRITING_OP_TO_RL:
		
		Led_state = SLOW_BLINK;
		
	    break;
	case SYSTEM_PARA_READING_SUCCESS:
	case SYSTEM_PARA_WRITING_SUCCESS:
		
		Led_state = FAST_BLINK;
		break;
		
	case SYSTEM_PARA_READING_ERROR:
	case SYSTEM_PARA_WRITING_ERROR:
		
		Led_state = ALWAYS_ON;
		break;
	default:
		Led_state = OFF;
		break;
   }


   switch(Led_state)
   {
    case OFF:
		 LED_PIN_OFF;
		break;
		
	case SLOW_BLINK:
		if(led_cnt&0x1f == 0)
		{
			LED_PIN_TOGGLE;
		}
		break;
		
       case FAST_BLINK:
		if(led_cnt&0x0f == 0)
		{
			LED_PIN_TOGGLE;
		}
		break;
		
	case ALWAYS_ON:
		LED_PIN_ON;
	    break;
		
	default:
		break;

   }
#endif
   
}
//----------------------------------//
void KeyInit(void)
{
	Sys_Key.Key_state = NO_KEY;
	
	Sys_Key.Reading_timer = 0;
	
	Sys_Key.Writing_timer = 0;

	Sys_Key.Timer_threshhold_reset = 1;

	Sys_Key.Timer_threshhold_act = 3;

}

void KeyScan(void)
{
   if(ReadKey_GetValue() == 0)
   {
	   Sys_Key.Reading_timer ++;
	   
        if((Sys_Key.Reading_timer >= Sys_Key.Timer_threshhold_act) && (Sys_Key.Key_state == NO_KEY))
	   {
		   Sys_Key.Reading_timer = 0;
           Sys_Key.Key_state = READING_KEY;
           
           if(Sys_state == SYSTEM_PARA_READING_ERROR || Sys_state == SYSTEM_PARA_READING_SUCCESS || 
           Sys_state == SYSTEM_PARA_WRITING_ERROR || Sys_state == SYSTEM_PARA_WRITING_SUCCESS || 
           Sys_state == SYSTEM_IDLE)
           {
                Sys_state = SYSTEM_PARA_READING_OP_FROM_RL;
           }
	   }
	   else
	   {
            Sys_Key.Reading_timer = 0;
            Sys_Key.Key_state = NO_KEY;
	   }
   }
   else if(WriteKey_GetValue() == 0)
   {
	   Sys_Key.Writing_timer ++;
	   
	   if((Sys_Key.Writing_timer >= Sys_Key.Timer_threshhold_act) && (Sys_Key.Key_state == NO_KEY))
	   {
		   Sys_Key.Writing_timer = 0;
		   Sys_Key.Key_state = WRITING_KEY;
           
		   if(Sys_state == SYSTEM_PARA_READING_ERROR || Sys_state == SYSTEM_PARA_READING_SUCCESS || 
           Sys_state == SYSTEM_PARA_WRITING_ERROR || Sys_state == SYSTEM_PARA_WRITING_SUCCESS || 
           Sys_state == SYSTEM_IDLE)
		   {
			   Sys_state = SYSTEM_PARA_WRITING_OP_DATA_FROM_FLASH;
		   }
	   }
	   else
	   {
           Sys_Key.Writing_timer = 0;
           Sys_Key.Key_state = NO_KEY;
       }
   }
   else
   {
	   Sys_Key.Writing_timer = 0;
	   Sys_Key.Reading_timer = 0;
	   Sys_Key.Key_state = NO_KEY;
   }
}


volatile static TMR1_TIMER_OBJECT tmr1Obj;

void TMR3_Initialize(void)
{
    uint32_t tcon_value = 0x00000000;
    //  TCKPS 1:64; TWDIS disabled; TCS PBCLK; TECS SOSC; SIDL disabled; TSYNC disabled; TWIP disabled; TGATE disabled; ON enabled; 
    T3CON = 0x8020;   
    tcon_value = 0x8020;  // Temporary storage of value
    T3CONCLR = _T3CON_ON_MASK;  // disable Timer, before loading the period/counter value
    // Period = 0.008 s; Frequency = 24000000 Hz; PR1 3000; 
    PR3 = 0xBB8;

    T3CON = tcon_value;//restore the TCON value
    IFS0CLR= 1 << _IFS0_T3IF_POSITION;
    IEC0bits.T3IE = true;
//    tmr3_obj.timerElapsed = false;
    /* Setup TMR1 Interrupt */
    TMR3_InterruptEnable();  /* Enable interrupt on the way out */
    TMR3_Start();
}


void TMR3_Start (void)
{
    T3CONSET = _T3CON_ON_MASK;
}


void TMR3_Stop (void)
{
    T3CONCLR = _T3CON_ON_MASK;
}


void TMR3_PeriodSet(uint16_t period)
{
    PR3 = period;
}


uint16_t TMR3_PeriodGet(void)
{
    return (uint16_t)PR3;
}


uint16_t TMR3_CounterGet(void)
{
    return((uint16_t)TMR3);
}

uint32_t TMR3_FrequencyGet(void)
{
    return (93750);
}

//void __attribute__((used)) TIMER_3_InterruptHandler (void)
void __attribute__ ((vector(_TIMER_3_VECTOR), interrupt(IPL1SOFT))) TMR3_ISR()
{
    uint32_t status = IFS0bits.T3IF;

    IFS0CLR = _IFS0_T3IF_MASK;

    if((tmr1Obj.callback_fn != NULL))
    {
        uintptr_t context = tmr1Obj.context;
        tmr1Obj.callback_fn(status, context);
    }
}


void TMR3_InterruptEnable(void)
{
    IEC0SET = _IEC0_T3IE_MASK;
}


void TMR3_InterruptDisable(void)
{
    IEC0CLR = _IEC0_T3IE_MASK;
}


void TMR3_CallbackRegister( TMR1_CALLBACK callback_fn, uintptr_t context )
{
    /* - Save callback_fn and context in local memory */
    tmr1Obj.callback_fn = callback_fn;
    tmr1Obj.context = context;
}

void TIMER3_InterruptSvcRoutine(uint32_t status, uintptr_t context)
{
    led_cnt ++;
}
void Timer3_Init()
{
//	TMR3_CallbackRegister(TIMER3_InterruptSvcRoutine, (uintptr_t)NULL);

	TMR3_Start();
}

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
