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
#include "flash_read_write.h"


#include "mcc_generated_files/system.h"
#include "mcc_generated_files/usb/usb.h"
#include "mcc_generated_files/usb/usb_host_cdc.h"
//#include "mcc_generated_files/usb/usb_host_cdc_interface.h"
#include "BLE_app_host_cdc_basic.h"
#include "Common.h"
#include <string.h>
#include <stdio.h>
#include "modbus_data_base.h"

/* ************************************************************************** */
/* ************************************************************************** */
/* Section: File Scope or Global Data                                         */
/* ************************************************************************** */
/* ************************************************************************** */

/*  A brief description of a section can be given directly below the section
    banner.
 */
const uint16_t modbus_reg_addr[]={
    0x0000,    //F00_00
    0x0001,    //F00_01
    0x0003,    //F00_03
    0x0004,    //F00_04
    0x0005,    //F00_05
    0x0006,    //F00_06
    0x0007,    //F00_07
    0x0008,    //F00_08
    0x000A,    //F00_10
    0x000B,    //F00_11
    0x000C,    //F00_12
    0x000D,    //F00_13
    0x000E,    //F00_14
    0x000F,    //F00_15
    0x0010,    //F00_16
    0x0011,    //F00_17
    0x0012,    //F00_18
    0x0013,    //F00_19
    0x0014,    //F00_20
    0x0015,    //F00_21
    0x0016,    //F00_22
    0x0017,    //F00_23
    0x0018,    //F00_24
    0x0019,    //F00_25
    0x001A,    //F00_26
    0x001B,    //F00_27
    0x001C,    //F00_28
    0x001D,    //F00_29
    0x001E,    //F00_30
    0x001F,    //F00_31
    0x0020,    //F00_32
    0x0021,    //F00_33
    0x0022,    //F00_34
    0x0023,    //F00_35
    0x0024,    //F00_36
    0x0025,    //F00_37
    0x0026,    //F00_38
    0x0027,    //F00_39
    0x0028,    //F00_40
    0x0100,    //F01_00
    0x0101,    //F01_01
    0x0102,    //F01_02
    0x0103,    //F01_03
    0x0104,    //F01_04
    0x0105,    //F01_05
    0x0106,    //F01_06
    0x0107,    //F01_07
    0x0108,    //F01_08
    0x0109,    //F01_09
    0x010A,    //F01_10
    0x010B,    //F01_11
    0x010C,    //F01_12
    0x010D,    //F01_13
    0x010E,    //F01_14
    0x0114,    //F01_20
    0x0115,    //F01_21
    0x0116,    //F01_22
    0x0117,    //F01_23
    0x0118,    //F01_24
    0x0119,    //F01_25
    0x011A,    //F01_26
    0x011B,    //F01_27
    0x011C,    //F01_28
    0x011D,    //F01_29
    0x011E,    //F01_30
    0x011F,    //F01_31
    0x0120,    //F01_32
    0x0121,    //F01_33
    0x0122,    //F01_34
    0x0123,    //F01_35
    0x0128,    //F01_40
    0x0129,    //F01_41
    0x012A,    //F01_42
    0x012B,    //F01_43
    0x012C,    //F01_44
    0x012D,    //F01_45
    0x012E,    //F01_46
    0x0201,    //F02_01
    0x0202,    //F02_02
    0x0203,    //F02_03
    0x0204,    //F02_04
    0x0205,    //F02_05
    0x0206,    //F02_06
    0x0207,    //F02_07
    0x020A,    //F02_10
    0x020B,    //F02_11
    0x020C,    //F02_12
    0x020D,    //F02_13
    0x020E,    //F02_14
    0x0214,    //F02_20
    0x0215,    //F02_21
    0x0216,    //F02_22
    0x0217,    //F02_23
    0x0218,    //F02_24
    0x021C,    //F02_28
    0x021E,    //F02_30
    0x021F,    //F02_31
    0x0220,    //F02_32
    0x0221,    //F02_33
    0x0222,    //F02_34
    0x0223,    //F02_35
    0x0224,    //F02_36
    0x0225,    //F02_37
    0x0226,    //F02_38
    0x022F,    //F02_47
    0x0230,    //F02_48
    0x0231,    //F02_49
    0x0232,    //F02_50
    0x0233,    //F02_51
    0x0234,    //F02_52
    0x0235,    //F02_53
    0x0237,    //F02_55
    0x0238,    //F02_56
    0x0239,    //F02_57
    0x023C,    //F02_60
    0x023D,    //F02_61
    0x023E,    //F02_62
    0x023F,    //F02_63
    0x0240,    //F02_64
    0x0300,    //F03_00
    0x0301,    //F03_01
    0x0302,    //F03_02
    0x0303,    //F03_03
    0x0304,    //F03_04
    0x0305,    //F03_05
    0x0306,    //F03_06
    0x0307,    //F03_07
    0x0308,    //F03_08
    0x0309,    //F03_09
    0x030A,    //F03_10
    0x030B,    //F03_11
    0x030C,    //F03_12
    0x030D,    //F03_13
    0x030E,    //F03_14
    0x030F,    //F03_15
    0x0310,    //F03_16
    0x0311,    //F03_17
    0x0312,    //F03_18
    0x0313,    //F03_19
    0x0314,    //F03_20
    0x0315,    //F03_21
    0x0316,    //F03_22
    0x0317,    //F03_23
    0x0318,    //F03_24
    0x0319,    //F03_25
    0x031A,    //F03_26
    0x031E,    //F03_30
    0x031F,    //F03_31
    0x0320,    //F03_32
    0x0321,    //F03_33
    0x0322,    //F03_34
    0x0323,    //F03_35
    0x0324,    //F03_36
    0x0325,    //F03_37
    0x0326,    //F03_38
    0x0327,    //F03_39
    0x0328,    //F03_40
    0x0329,    //F03_41
    0x032A,    //F03_42
    0x032B,    //F03_43
    0x032C,    //F03_44
    0x032D,    //F03_45
    0x032E,    //F03_46
    0x032F,    //F03_47
    0x0330,    //F03_48
    0x0333,    //F03_51
    0x0334,    //F03_52
    0x0335,    //F03_53
    0x0336,    //F03_54
    0x0337,    //F03_55
    0x0338,    //F03_56
    0x0339,    //F03_57
    0x033C,    //F03_60
    0x033D,    //F03_61
    0x033E,    //F03_62
    0x0341,    //F03_65
    0x0342,    //F03_66
    0x0343,    //F03_67
    0x0344,    //F03_68
    0x0346,    //F03_70
    0x0347,    //F03_71
    0x0348,    //F03_72
    0x0349,    //F03_73
    0x034B,    //F03_75
    0x034C,    //F03_76
    0x0350,    //F03_80
    0x0351,    //F03_81
    0x0352,    //F03_82
    0x0353,    //F03_83
    0x0354,    //F03_84
    0x0355,    //F03_85
    0x0356,    //F03_86
    0x0357,    //F03_87
    0x0358,    //F03_88
    0x0359,    //F03_89
    0x035A,    //F03_90
    0x035B,    //F03_91
    0x035C,    //F03_92
    0x035D,    //F03_93
    0x035E,    //F03_94
    0x035F,    //F03_95
    0x0400,    //F04_00
    0x0401,    //F04_01
    0x0402,    //F04_02
    0x0403,    //F04_03
    0x0404,    //F04_04
    0x0405,    //F04_05
    0x0406,    //F04_06
    0x0407,    //F04_07
    0x0408,    //F04_08
    0x040A,    //F04_10
    0x040B,    //F04_11
    0x040C,    //F04_12
    0x040D,    //F04_13
    0x040E,    //F04_14
    0x040F,    //F04_15
    0x0410,    //F04_16
    0x0411,    //F04_17
    0x0412,    //F04_18
    0x0413,    //F04_19
    0x0414,    //F04_20
    0x0415,    //F04_21
    0x0416,    //F04_22
    0x0417,    //F04_23
    0x0418,    //F04_24
    0x0419,    //F04_25
    0x041E,    //F04_30
    0x041F,    //F04_31
    0x0420,    //F04_32
    0x0421,    //F04_33
    0x0422,    //F04_34
    0x0423,    //F04_35
    0x042D,    //F04_45
    0x042E,    //F04_46
    0x042F,    //F04_47
    0x0432,    //F04_50
    0x0433,    //F04_51
    0x0434,    //F04_52
    0x0435,    //F04_53
    0x0436,    //F04_54
    0x0437,    //F04_55
    0x0438,    //F04_56
    0x0439,    //F04_57
    0x043A,    //F04_58
    0x043B,    //F04_59
    0x043C,    //F04_60
    0x043D,    //F04_61
    0x043E,    //F04_62
    0x043F,    //F04_63
    0x0440,    //F04_64
    0x0500,    //F05_00
    0x0501,    //F05_01
    0x0502,    //F05_02
    0x0503,    //F05_03
    0x0504,    //F05_04
    0x0505,    //F05_05
    0x0506,    //F05_06
    0x0507,    //F05_07
    0x0508,    //F05_08
    0x0509,    //F05_09
    0x050A,    //F05_10
    0x050B,    //F05_11
    0x050C,    //F05_12
    0x050D,    //F05_13
    0x050E,    //F05_14
    0x050F,    //F05_15
    0x0510,    //F05_16
    0x0511,    //F05_17
    0x0512,    //F05_18
    0x0513,    //F05_19
    0x0514,    //F05_20
    0x0515,    //F05_21
    0x0516,    //F05_22
    0x0517,    //F05_23
    0x0518,    //F05_24
    0x0519,    //F05_25
    0x051A,    //F05_26
    0x051B,    //F05_27
    0x051E,    //F05_30
    0x051F,    //F05_31
    0x0520,    //F05_32
    0x0521,    //F05_33
    0x0522,    //F05_34
    0x0523,    //F05_35
    0x0524,    //F05_36
    0x0528,    //F05_40
    0x0529,    //F05_41
    0x052A,    //F05_42
    0x052B,    //F05_43
    0x0532,    //F05_50
    0x0533,    //F05_51
    0x0534,    //F05_52
    0x0535,    //F05_53
    0x0536,    //F05_54
    0x0537,    //F05_55
    0x0538,    //F05_56
    0x0539,    //F05_57
    0x053A,    //F05_58
    0x053B,    //F05_59
    0x053C,    //F05_60
    0x053D,    //F05_61
    0x053E,    //F05_62
    0x053F,    //F05_63
    0x0540,    //F05_64
    0x0541,    //F05_65
    0x0542,    //F05_66
    0x0543,    //F05_67
    0x0546,    //F05_70
    0x0547,    //F05_71
    0x0548,    //F05_72
    0x0549,    //F05_73
    0x054A,    //F05_74
    0x054B,    //F05_75
    0x054C,    //F05_76
    0x054D,    //F05_77
    0x0550,    //F05_80
    0x0551,    //F05_81
    0x0552,    //F05_82
    0x0553,    //F05_83
    0x0554,    //F05_84
    0x0555,    //F05_85
    0x0556,    //F05_86
    0x0557,    //F05_87
    0x0558,    //F05_88
    0x0600,    //F06_00
    0x0601,    //F06_01
    0x0602,    //F06_02
    0x0603,    //F06_03
    0x0604,    //F06_04
    0x0605,    //F06_05
    0x0606,    //F06_06
    0x0607,    //F06_07
    0x0608,    //F06_08
    0x060A,    //F06_10
    0x060B,    //F06_11
    0x060C,    //F06_12
    0x060D,    //F06_13
    0x060E,    //F06_14
    0x060F,    //F06_15
    0x0610,    //F06_16
    0x0614,    //F06_20
    0x0615,    //F06_21
    0x0616,    //F06_22
    0x0617,    //F06_23
    0x0618,    //F06_24
    0x0619,    //F06_25
    0x061A,    //F06_26
    0x061B,    //F06_27
    0x061C,    //F06_28
    0x061D,    //F06_29
    0x061E,    //F06_30
    0x061F,    //F06_31
    0x0620,    //F06_32
    0x0621,    //F06_33
    0x0622,    //F06_34
    0x0623,    //F06_35
    0x0624,    //F06_36
    0x0625,    //F06_37
    0x0626,    //F06_38
    0x0628,    //F06_40
    0x0629,    //F06_41
    0x062A,    //F06_42
    0x062B,    //F06_43
    0x062C,    //F06_44
    0x0632,    //F06_50
    0x0633,    //F06_51
    0x0634,    //F06_52
    0x0635,    //F06_53
    0x0636,    //F06_54
    0x0637,    //F06_55
    0x0638,    //F06_56
    0x0639,    //F06_57
    0x063A,    //F06_58
    0x063B,    //F06_59
    0x063C,    //F06_60
    0x063D,    //F06_61
    0x063E,    //F06_62
    0x063F,    //F06_63
    0x0640,    //F06_64
    0x0641,    //F06_65
    0x0642,    //F06_66
    0x0643,    //F06_67
    0x0644,    //F06_68
    0x0645,    //F06_69
    0x0646,    //F06_70
    0x0647,    //F06_71
    0x0648,    //F06_72
    0x0649,    //F06_73
    0x064A,    //F06_74
    0x064B,    //F06_75
    0x064C,    //F06_76
    0x064D,    //F06_77
    0x0700,    //F07_00
    0x0701,    //F07_01
    0x0702,    //F07_02
    0x0703,    //F07_03
    0x0705,    //F07_05
    0x0706,    //F07_06
    0x0707,    //F07_07
    0x070A,    //F07_10
    0x070B,    //F07_11
    0x070C,    //F07_12
    0x070F,    //F07_15
    0x0710,    //F07_16
    0x0711,    //F07_17
    0x0712,    //F07_18
    0x0714,    //F07_20
    0x0715,    //F07_21
    0x0716,    //F07_22
    0x0717,    //F07_23
    0x0718,    //F07_24
    0x0719,    //F07_25
    0x071A,    //F07_26
    0x071B,    //F07_27
    0x071C,    //F07_28
    0x071D,    //F07_29
    0x071E,    //F07_30
    0x071F,    //F07_31
    0x0720,    //F07_32
    0x0721,    //F07_33
    0x0722,    //F07_34
    0x0728,    //F07_40
    0x0729,    //F07_41
    0x072A,    //F07_42
    0x072B,    //F07_43
    0x072C,    //F07_44
    0x072D,    //F07_45
    0x072E,    //F07_46
    0x072F,    //F07_47
    0x0800,    //F08_00
    0x0801,    //F08_01
    0x0802,    //F08_02
    0x0803,    //F08_03
    0x0804,    //F08_04
    0x0805,    //F08_05
    0x0806,    //F08_06
    0x0807,    //F08_07
    0x0808,    //F08_08
    0x081E,    //F08_30
    0x081F,    //F08_31
    0x0820,    //F08_32
    0x0821,    //F08_33
    0x0822,    //F08_34
    0x0823,    //F08_35
    0x0824,    //F08_36
    0x0825,    //F08_37
    0x0A00,    //F10_00
    0x0A01,    //F10_01
    0x0A02,    //F10_02
    0x0A03,    //F10_03
    0x0A04,    //F10_04
    0x0A05,    //F10_05
    0x0A06,    //F10_06
    0x0A0A,    //F10_10
    0x0A0B,    //F10_11
    0x0A0C,    //F10_12
    0x0A0D,    //F10_13
    0x0A0E,    //F10_14
    0x0A0F,    //F10_15
    0x0A10,    //F10_16
    0x0A11,    //F10_17
    0x0A12,    //F10_18
    0x0A13,    //F10_19
    0x0A14,    //F10_20
    0x0A15,    //F10_21
    0x0A16,    //F10_22
    0x0A17,    //F10_23
    0x0A18,    //F10_24
    0x0A19,    //F10_25
    0x0A1A,    //F10_26
    0x0A1B,    //F10_27
    0x0A1C,    //F10_28
    0x0A1E,    //F10_30
    0x0A1F,    //F10_31
    0x0A20,    //F10_32
    0x0A21,    //F10_33
    0x0A22,    //F10_34
    0x0A23,    //F10_35
    0x0A24,    //F10_36
    0x0A28,    //F10_40
    0x0A29,    //F10_41
    0x0A2A,    //F10_42
    0x0A2B,    //F10_43
    0x0A2C,    //F10_44
    0x0A2D,    //F10_45
    0x0A2E,    //F10_46
    0x0A2F,    //F10_47
    0x0A30,    //F10_48
    0x0A31,    //F10_49
    0x0A32,    //F10_50
    0x0A33,    //F10_51
    0x0A35,    //F10_53
    0x0A36,    //F10_54
    0x0A37,    //F10_55
    0x0A38,    //F10_56
    0x0A39,    //F10_57
    0x0A3A,    //F10_58
    0x0A3B,    //F10_59
    0x0B00,    //F11_00
    0x0B01,    //F11_01
    0x0B02,    //F11_02
    0x0B03,    //F11_03
    0x0B04,    //F11_04
    0x0B05,    //F11_05
    0x0B06,    //F11_06
    0x0B0A,    //F11_10
    0x0B0B,    //F11_11
    0x0B0C,    //F11_12
    0x0B0D,    //F11_13
    0x0B0E,    //F11_14
    0x0B0F,    //F11_15
    0x0B10,    //F11_16
    0x0B11,    //F11_17
    0x0B12,    //F11_18
    0x0B14,    //F11_20
    0x0B15,    //F11_21
    0x0B16,    //F11_22
    0x0B17,    //F11_23
    0x0B18,    //F11_24
    0x0B19,    //F11_25
    0x0B1A,    //F11_26
    0x0B1B,    //F11_27
    0x0B1E,    //F11_30
    0x0B1F,    //F11_31
    0x0B20,    //F11_32
    0x0B21,    //F11_33
    0x0B22,    //F11_34
    0x0C00,    //F12_00
    0x0C01,    //F12_01
    0x0C02,    //F12_02
    0x0C03,    //F12_03
    0x0C04,    //F12_04
    0x0C05,    //F12_05
    0x0C06,    //F12_06
    0x0C07,    //F12_07
    0x0C08,    //F12_08
    0x0C09,    //F12_09
    0x0C0A,    //F12_10
    0x0C0B,    //F12_11
    0x0C0C,    //F12_12
    0x0C0D,    //F12_13
    0x0C0E,    //F12_14
    0x0C0F,    //F12_15
    0x0C10,    //F12_16
    0x0C1E,    //F12_30
    0x0C20,    //F12_32
    0x0C21,    //F12_33
    0x0C28,    //F12_40
    0x0C29,    //F12_41
    0x0C2A,    //F12_42
    0x0C32,    //F12_50
    0x0C33,    //F12_51
    0x0C34,    //F12_52
    0x0C35,    //F12_53
    0x0C36,    //F12_54
    0x0C37,    //F12_55
    0x0C38,    //F12_56
    0x0C39,    //F12_57
    0x0C3A,    //F12_58
    0x0C3B,    //F12_59
    0x0C3C,    //F12_60
    0x0D00,    //F13_00
    0x0D01,    //F13_01
    0x0D02,    //F13_02
    0x0D03,    //F13_03
    0x0D04,    //F13_04
    0x0D05,    //F13_05
    0x0D06,    //F13_06
    0x0D07,    //F13_07
    0x0D08,    //F13_08
    0x0D09,    //F13_09
    0x0D0A,    //F13_10
    0x0D0B,    //F13_11
    0x0D0C,    //F13_12
    0x0D0D,    //F13_13
    0x0D0E,    //F13_14
    0x0D0F,    //F13_15
    0x0D10,    //F13_16
    0x0D11,    //F13_17
    0x0D12,    //F13_18
    0x0D13,    //F13_19
    0x0D15,    //F13_21
    0x0D16,    //F13_22
    0x0D17,    //F13_23
    0x0D18,    //F13_24
    0x0D19,    //F13_25
    0x0D1A,    //F13_26
    0x0D1B,    //F13_27
    0x0D1C,    //F13_28
    0x0D1D,    //F13_29
    0x0D1E,    //F13_30
    0x0D1F,    //F13_31
    0x0D20,    //F13_32
    0x0D21,    //F13_33
    0x0E00,    //F14_00
    0x0E01,    //F14_01
    0x0E02,    //F14_02
    0x0E03,    //F14_03
    0x0E04,    //F14_04
    0x0E05,    //F14_05
    0x0E06,    //F14_06
    0x0E07,    //F14_07
    0x0E08,    //F14_08
    0x0E09,    //F14_09
    0x0E0A,    //F14_10
    0x0E0B,    //F14_11
    0x0E0C,    //F14_12
    0x0E0D,    //F14_13
    0x0E0E,    //F14_14
    0x0E0F,    //F14_15
    0x0E10,    //F14_16
    0x0E11,    //F14_17
    0x0E12,    //F14_18
    0x0E13,    //F14_19
    0x0E14,    //F14_20
    0x0E15,    //F14_21
    0x0E16,    //F14_22
    0x0E17,    //F14_23
    0x0E18,    //F14_24
    0x0E19,    //F14_25
    0x0E1A,    //F14_26
    0x0E1B,    //F14_27
    0x0E1C,    //F14_28
    0x0E1D,    //F14_29
    0x0E1E,    //F14_30
    0x0E1F,    //F24_31
    0x0E20,    //F14_32
    0x0E21,    //F14_33
    0x0E22,    //F14_34
    0x0E23,    //F14_35
    0x0E24,    //F14_36
    0x0E25,    //F14_37
    0x0E26,    //F14_38
    0x0E27,    //F14_39
    0x0E28,    //F14_40
    0x0E29,    //F14_41
    0x0E2A,    //F14_42
    0x0E2B,    //F14_43
    0x0E2C,    //F14_44
    0x0E2D,    //F14_45
    0x2000,    //U_2000
    0x2001,    //U_2001
    0x2002,    //U_2002
    0x2003,    //U_2003
    0x2004,    //U_2004
    0x2005,    //U_2005
    0x2006,    //U_2006
    0x2007,    //U_2007
    0x2008,    //U_2008
    0x2009,    //U_2009
    0x200A,    //U_200A
    0x200B,    //U_200B
    0x200C,    //U_200C
    0x200D,    //U_200D
    0x200E,    //U_200E
    0x200F,    //U_200F
    0x2010,    //U_2010
    0x2011,    //U_2011
    0x2012,    //U_2012
    0x2013,    //U_2013
    0x2014,    //U_2014
    0x2015,    //U_2015
    0x2016,    //U_2016
    0x2017,    //U_2017
    0x2018,    //U_2018
    0x2019,    //U_2019
    0x3000,    //U_3000
    0x3001,    //U_3001
    0x3002,    //U_3002
    0x3003,    //U_3003
    0x3004,    //U_3004
    0x3005,    //U_3005
    0x3006,    //U_3006
    0x3007,    //U_3007
    0x3008,    //U_3008
    0x3009,    //U_3009
    0x300A,    //U_300A
    0x300B,    //U_300B
    0x300C,    //U_300C
    0x300D,    //U_300D
    0x300E,    //U_300E
    0x300F,    //U_300F
    0x3010,    //U_3010
    0x3011,    //U_3011
    0x3012,    //U_3012
    0x3013,    //U_3013
    0x3014,    //U_3014
    0x3015,    //U_3015
    0x3016,    //U_3016
    0x3017,    //U_3017
    0x3018,    //U_3018
    0x3019,    //U_3019
    0x301A,    //U_301A
    0x301B,    //U_301B
    0x301C,    //U_301C
    0x301D,    //U_301D
    0x301E,    //U_301E
    0x301F,    //U_301F
    0x3100,    //U_3100
    0x3101,    //U_3101
    0x3102,    //U_3102
    0x3103,    //U_3103
    0x3104,    //U_3104
    0x3105,    //U_3105
    0x3106,    //U_3106
    0x3107,    //U_3107
    0x3108,    //U_3108
    0x3109,    //U_3109
    0x310A,    //U_310A
    0x310B,    //U_310B
    0x310C,    //U_310C
    0x310D,    //U_310D
    0x310E,    //U_310E
    0x310F,    //U_310F
    0x3110,    //U_3110
    0x3111,    //U_3111
    0x3112,    //U_3112
    0x3113,    //U_3113
    0x3114,    //U_3114
    0x3115,    //U_3115
    0x3116,    //U_3116
    0x3117,    //U_3117
    0x3118,    //U_3118
    0x3119,    //U_3119
    0x311A,    //U_311A
    0x311B,    //U_311B
    0x311C,    //U_311C
    0x311D,    //U_311D
    0x311E,    //U_311E
    0x311F,    //U_311F
    0x3400,    //U_3400
    0x3401,    //U_3401
    0x3402,    //U_3402
    0x3403,    //U_3403
    0x3404,    //U_3404
    0x3405,    //U_3405
    0x3406,    //U_3406
    0x3407,    //U_3407
    0x3408,    //U_3408
    0x3409,    //U_3409
    0x340A,    //U_340A
    0x340B,    //U_340B
    0x340C,    //U_340C
    0x340D,    //U_340D
    0x340E,    //U_340E
    0x340F,    //U_340F
    0x3410,    //U_3410
    0x3411,    //U_3411
    0x3412,    //U_3412
    0x3413,    //U_3413
    0x3414,    //U_3414
    0x3415,    //U_3415
    0x3416,    //U_3416
    0x3417,    //U_3417
    0x3418,    //U_3418
    0x3419,    //U_3419
    0x341A,    //U_341A
    0x341B,    //U_341B
    0x341C,    //U_341C
    0x341D,    //U_341D
    0x341E,    //U_341E
    0x341F,    //U_341F
    0x3500,    //U_3500
    0x3501,    //U_3501
    0x3502,    //U_3502
    0x3503,    //U_3503
    0x3504,    //U_3504
    0x3505,    //U_3505
    0x3506,    //U_3506
    0x3507,    //U_3507
    0x3508,    //U_3508
    0x3509,    //U_3509
    0x350A,    //U_350A
    0x350B,    //U_350B
    0x350C,    //U_350C
    0x350D,    //U_350D
    0x350E,    //U_350E
    0x350F,    //U_350F
    0x3600,    //U_3600
    0x3601,    //U_3601
    0x3602,    //U_3602
    0x3603,    //U_3603
    0x3604,    //U_3604
    0x3605,    //U_3605
    0x3606,    //U_3606
    0x3607,    //U_3607
    0x3608,    //U_3608
    0x3609,    //U_3609
    0x360A,    //U_360A
    0x360B,    //U_360B
    0x360C,    //U_360C
    0x360D,    //U_360D
    0x360E,    //U_360E
    0x360F,    //U_360F
    0x3610,    //U_3610
    0x3611,    //U_3611
    0x3612,    //U_3612
    0x3613,    //U_3613
    0x3614,    //U_3614
    0x3615,    //U_3615
    0x3616,    //U_3616
    0x3617,    //U_3617
    0x3618,    //U_3618
    0x3619,    //U_3619
    0x361A,    //U_361A
    0x361B,    //U_361B
    0x361C,    //U_361C
    0x361D,    //U_361D
    0x361E,    //U_361E
    0x361F,    //U_361F
    0x5700,    //F23_00
    0x5701,    //F23_01
    0x5702,    //F23_02
    0x5703,    //F23_03
    0x5704,    //F23_04
    0x5705,    //F23_05
    0x5706,    //F23_06
    0x570A,    //F23_10
    0x570B,    //F23_11
    0x570C,    //F23_12
    0x570D,    //F23_13
    0x570E,    //F23_14
    0x570F,    //F23_15
    0x5714,    //F23_20
    0x5715,    //F23_21
    0x5716,    //F23_22
    0x5717,    //F23_23
    0x5718,    //F23_24
    0x5719,    //F23_25
    0x571E,    //F23_30
    0x571F,    //F23_31
    0x5720,    //F23_32
    0x6101,    //U_6101
    0x6102,    //U_6102
    0x6103,    //U_6103
    0x6104,    //U_6104
    0x6105,    //U_6105
    0x6106,    //U_6106
/*Only available for ASI*/
    0x6107,    //U_6107
    0x6108,    //U_6108
    0x6109,    //U_6109
    0x610A,    //U_610A
    0x610B,    //U_610B
    0x610C,    //U_610C
    0x610D,    //U_610D
    0x610E,    //U_610E
    0x610F,    //U_610F
    0x6110,    //U_6110
    0x6111,    //U_6111
    0x6112,    //U_6112
    0x6113,    //U_6113
    0x6114,    //U_6114
    0x6115,    //U_6115
    0x6116,    //U_6116
    0x6117,    //U_6117
    0x6118,    //U_6118
    0x6119,    //U_6119
    0x611A,    //U_611A
    0x611B,    //U_611B
    0x611C,    //U_611C
    0x611E,    //U_611E
    0x611F,    //U_611F
    0x6120,    //U_6120
    0x6121,    //U_6121
    0x6122,    //U_6122
    0x6123,    //U_6123
    0x6124,    //U_6124
    0x6125,    //U_6125
    0x6126,    //U_6126
    0x6127,    //U_6127
    0x6128,    //U_6128
    0x6129,    //U_6129
/* U_6002 shows the type of Rapidlink, it is read only
 * 0:           No communication
 * 4:           PN
 * Other value: ASI:                          */
    0x6002,    //U_6002
	};// 873

#define ADD_REG_LENGTH   sizeof(modbus_reg_addr)/sizeof(uint16_t) //873
#define ADD_REG_LENGTH_WRITE (ADD_REG_LENGTH - 1)

union FLASH_DATA_BUFF Flash_Data_Buff;

uint16_t addr_cnt = 0;// Global Data   
uint8_t Type_Before;
uint8_t Type_Now;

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
uint16_t Get_sizeof_addr()
{
  return sizeof(modbus_reg_addr)/sizeof(uint16_t);
}
void Flash_Data_Init()
{
    uint16_t i = 0;

	/*Flash_Data_Buff.Flash_stc_data.Data_size = 0;
	
	Flash_Data_Buff.Flash_stc_data.Data_size_un = 0;
	
	Flash_Data_Buff.Flash_stc_data.Check_sum = 0;
	
	Flash_Data_Buff.Flash_stc_data.Check_sum_un = 0;

	for(i = 0;i< FLASH_DATA_BUFF_SIZE * 2;i++)
	{
		Flash_Data_Buff.Flash_stc_data.Data_buff[i] = 0;

	}*/
	for(i = 0;i< DATA_BUFF_SIZE;i++)
	{
		Flash_Data_Buff.DataBuff[i] = 0;

	}
}

uint16_t Do_CRC(uint8_t *ptr, uint8_t len)
{    
    uint8_t i = 0;
    uint16_t crc = 0xFFFF;
    while(len--)
	{        
	    crc ^= *(ptr)++;
	    for (i = 0; i < 8; ++i)
		{            
		     if (crc & 1)
                crc = (crc >> 1) ^ 0xA001;
	         else   
			 	crc = (crc >> 1);
	    }    
	} 
    crc = (crc >> 8) + (crc << 8);
	 return crc;
}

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
	


uint8_t Modbus_Read_Data_Cmd_Pack()
{

   uint8_t rev = 0;
   unsigned short Crc = 0;
   uint8_t i = 0;

   Receive_From_Flash_Cmd_Data[0] = MASTER_ADDR;
   Receive_From_Flash_Cmd_Data[1] = READ_CMD;
   
   if((Read_Retry_cnt > 0) && (addr_cnt > 0))
   {
       addr_cnt --;
   }
   if( addr_cnt < ADD_REG_LENGTH)
   {
	   Receive_From_Flash_Cmd_Data[2] = ((modbus_reg_addr[addr_cnt])>>8);
	   Receive_From_Flash_Cmd_Data[3] = ((modbus_reg_addr[addr_cnt])&0xFF);
	   rev = 0;
	   addr_cnt ++;
   }
   else
   {
	   Receive_From_Flash_Cmd_Data[2] = 0;
	   Receive_From_Flash_Cmd_Data[3] = 0;
	   addr_cnt = 0;
	   rev = 1;//finished
   }
   	   Receive_From_Flash_Cmd_Data[4] = 0x00;
	   Receive_From_Flash_Cmd_Data[5] = ONE_RW_REG_NUM;

	   Crc = Do_CRC(Receive_From_Flash_Cmd_Data,6);

       Receive_From_Flash_Cmd_Data[6] = (Crc>>8);
       Receive_From_Flash_Cmd_Data[7] = (Crc&0xFF);
	   Receive_From_Flash_Cmd_Size = 8;
	   return rev;
}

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

uint8_t Modbus_Read_Data_Result_UnPack()
{
	uint8_t rev = 0;// no error
    uint16_t data_tmp=0;
	int i = 0;
	unsigned short Crc = 0;
	if(Flash_Receive_From_USB_Size != 7)
	{
       rev = 1;//error
       return rev;
	}

    Crc = Do_CRC(Flash_Receive_From_USB_Data,5);
    if( (Crc>>8)!= Flash_Receive_From_USB_Data[5] || (Crc&0xFF)!= Flash_Receive_From_USB_Data[6])
    {
        rev = 1;
    }
    else
    {
        rev = 0;
        data_tmp = Flash_Receive_From_USB_Data[3];
        data_tmp <<= 8;
        data_tmp += Flash_Receive_From_USB_Data[4];
        if(addr_cnt >= 1)
        {                
//			   Flash_Data_Buff.Flash_stc_data.Data_buff[addr_cnt - 1] = ((uint16_t)Flash_Receive_From_USB_Data[3])<<8 + Flash_Receive_From_USB_Data[4];
            Flash_Data_Buff.Flash_stc_data.Data_buff[addr_cnt - 1] = data_tmp;
        }
    }
    return rev;
}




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

uint8_t Modbus_Write_Data_Cmd_Pack()
{
   //static uint16_t addr_cnt = 0;
   uint8_t rev = 0;
   unsigned short Crc = 0;
   uint8_t i = 0;

   Receive_From_Flash_Cmd_Data[0] = MASTER_ADDR;
   Receive_From_Flash_Cmd_Data[1] = WRITE_CMD;
 
   if((Write_Retry_cnt > 0) && (addr_cnt > 0))
   {
       addr_cnt --;
   }
   
   if((addr_cnt >= ADD_REG_LENGTH_WRITE) || ((modbus_reg_addr[addr_cnt] == 0x6107) && (Type_Now == PN_TYPE)))
   {
	   Receive_From_Flash_Cmd_Data[2] = 0;
	   Receive_From_Flash_Cmd_Data[3] = 0;
	   Receive_From_Flash_Cmd_Data[4] = 0x00;
	   Receive_From_Flash_Cmd_Data[5] = 0x00;
	   addr_cnt = 0;
	   rev = 1;//finished
   }
   else if(addr_cnt < ADD_REG_LENGTH_WRITE)
   {
	   Receive_From_Flash_Cmd_Data[2] = ((modbus_reg_addr[addr_cnt])>>8);
	   Receive_From_Flash_Cmd_Data[3] = ((modbus_reg_addr[addr_cnt])&0xFF);
	   Receive_From_Flash_Cmd_Data[4] = (uint8_t)((Flash_Data_Buff.Flash_stc_data.Data_buff[addr_cnt])>>8);
	   Receive_From_Flash_Cmd_Data[5] = (uint8_t)(Flash_Data_Buff.Flash_stc_data.Data_buff[addr_cnt] & 0xFF);
       
       /*Write data to the EEPROM of Rapidlink*/
       if(Receive_From_Flash_Cmd_Data[2] <= 0x0F)
           Receive_From_Flash_Cmd_Data[2] |= 0x10;
       if((Receive_From_Flash_Cmd_Data[2]&0xF0) == 0x50)
           Receive_From_Flash_Cmd_Data[2] |= 0x80;
       
	   rev = 0;
	   addr_cnt ++;
   }

	   Crc = Do_CRC(Receive_From_Flash_Cmd_Data,6);

	   Receive_From_Flash_Cmd_Data[6] = (Crc>>8);
       Receive_From_Flash_Cmd_Data[7] = (Crc&0xFF);

	   
	   Receive_From_Flash_Cmd_Size = 8;

	   return rev;
}



uint8_t Modbus_Write_Data_Result_UnPack()
{
	uint8_t rev = 0;// no error
	uint8_t i = 0;
    
    if(Flash_Receive_From_USB_Size == 8)
	{
        for(i = 0;i<8;i++)
        {
            if(Flash_Receive_From_USB_Data[i] != Receive_From_Flash_Cmd_Data[i])
            {
                rev = 1;
                break;
		  }
	  }  
	}
	else 
	{
        rev = 1;//error
	}
    return rev;
}



uint8_t Modbus_Write_Read_Data_Retry_Cnt()
{   
    static uint8_t Retry_cnt = 5;

	addr_cnt = 0;

	Retry_cnt --;

	return Retry_cnt;

}

uint8_t Modbus_Read_Write_is_Completed()
{
	uint8_t rev = 0;// not completed

	if(addr_cnt == ADD_REG_LENGTH)
	{
		rev = 1;//completed
	}

	return rev;
}


void Get_Data_From_Flash()
{

}

uint16_t Checksum8_16(uint16_t *addr, uint16_t length)
{
    uint16_t i = 0, checksum = 0;                           //temps

    checksum = 0;                                   //initialize checksum
    
    if (length > 0)
    {
        for (i = 0; i < length; i++)
        {
            checksum += *addr++;
        }
    }
    return(checksum);
}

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
