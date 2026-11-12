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

#ifndef _MODEBUS_DATA_BASE_H    /* Guard against multiple inclusion */
#define _MODEBUS_DATA_BASE_H


/* ************************************************************************** */
/* ************************************************************************** */
/* Section: Included Files                                                    */
/* ************************************************************************** */
/* ************************************************************************** */

/* This section lists the other files that are included in this file.
 */

/* TODO:  Include other files here if needed. */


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
	
	
    // *****************************************************************************
    // *****************************************************************************
    // Section: Data Types
    // *****************************************************************************
    // *****************************************************************************

    /*  A brief description of a section can be given directly below the section
        banner.
     */

#define MASTER_ADDR      0x01
#define ONE_RW_REG_NUM   0x01
#define WRITE_CMD        0x06
#define READ_CMD         0x03
		
#define FLASH_DATA_BUFF_SIZE 1000     // uint16_t
#define FlASH_ONE_PAGE_SIZE  2048    //page size 2048 byte
#define DATA_BUFF_SIZE (FlASH_ONE_PAGE_SIZE/sizeof(uint32_t)) //512 dword 
#define ASI_TYPE         1
#define PN_TYPE          2
    
extern uint8_t Type_Before;
extern uint8_t Type_Now;

struct FLASH_DATA_STC
{
   uint16_t Data_size;
   uint16_t Data_size_un;
   uint16_t Check_sum;
   uint16_t Check_sum_un;
   uint16_t Data_buff[FlASH_ONE_PAGE_SIZE/2 - 4];
//   uint16_t Data_buff[FLASH_DATA_BUFF_SIZE];
//   uint16_t Reserved[(FlASH_ONE_PAGE_SIZE/2 - FLASH_DATA_BUFF_SIZE)*2 - 4];
};

union FLASH_DATA_BUFF
{
	struct FLASH_DATA_STC Flash_stc_data;
	uint32_t DataBuff[DATA_BUFF_SIZE];
};

    extern const uint16_t modbus_reg_addr[];
	extern uint16_t addr_cnt;
	extern union FLASH_DATA_BUFF Flash_Data_Buff;
    extern uint16_t Get_sizeof_addr();
    extern uint16_t Checksum8_16(uint16_t *addr, uint16_t length);
    extern uint8_t Modbus_Write_Data_Cmd_Pack();
    extern uint8_t Modbus_Write_Data_Result_UnPack();
    extern uint8_t Modbus_Read_Data_Result_UnPack();
    extern  void Flash_Data_Init();
    extern  uint8_t Modbus_Read_Data_Cmd_Pack();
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


    /* Provide C++ Compatibility */
#ifdef __cplusplus
}
#endif

#endif /* _EXAMPLE_FILE_NAME_H */

/* *****************************************************************************
 End of File
 */
