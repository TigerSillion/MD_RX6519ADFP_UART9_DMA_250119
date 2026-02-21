/***********************************************************************************************************************
* DISCLAIMER
* This software is supplied by Renesas Electronics Corporation and is only intended for use with Renesas products.
* No other uses are authorized. This software is owned by Renesas Electronics Corporation and is protected under all
* applicable laws, including copyright laws. 
* THIS SOFTWARE IS PROVIDED "AS IS" AND RENESAS MAKES NO WARRANTIES REGARDING THIS SOFTWARE, WHETHER EXPRESS, IMPLIED
* OR STATUTORY, INCLUDING BUT NOT LIMITED TO WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND
* NON-INFRINGEMENT.  ALL SUCH WARRANTIES ARE EXPRESSLY DISCLAIMED.TO THE MAXIMUM EXTENT PERMITTED NOT PROHIBITED BY
* LAW, NEITHER RENESAS ELECTRONICS CORPORATION NOR ANY OF ITS AFFILIATED COMPANIES SHALL BE LIABLE FOR ANY DIRECT,
* INDIRECT, SPECIAL, INCIDENTAL OR CONSEQUENTIAL DAMAGES FOR ANY REASON RELATED TO THIS SOFTWARE, EVEN IF RENESAS OR
* ITS AFFILIATES HAVE BEEN ADVISED OF THE POSSIBILITY OF SUCH DAMAGES.
* Renesas reserves the right, without notice, to make changes to this software and to discontinue the availability 
* of this software. By using this software, you agree to the additional terms and conditions found by accessing the 
* following link:
* http://www.renesas.com/disclaimer
*
* Copyright (C) 2022 Renesas Electronics Corporation. All rights reserved.
***********************************************************************************************************************/

/***********************************************************************************************************************
* File Name        : Config_SCI9.c
* Component Version: 1.12.0
* Device(s)        : R5F56519AxFP
* Description      : This file implements device driver for Config_SCI9.
***********************************************************************************************************************/

/***********************************************************************************************************************
Pragma directive
***********************************************************************************************************************/
/* Start user code for pragma. Do not edit comment generated here */
/* End user code. Do not edit comment generated here */

/***********************************************************************************************************************
Includes
***********************************************************************************************************************/
#include "r_cg_macrodriver.h"
#include "Config_SCI9.h"
/* Start user code for include. Do not edit comment generated here */
/* End user code. Do not edit comment generated here */
#include "r_cg_userdefine.h"

/***********************************************************************************************************************
Global variables and functions
***********************************************************************************************************************/
/* Start user code for global. Do not edit comment generated here */
/* End user code. Do not edit comment generated here */

/***********************************************************************************************************************
* Function Name: R_Config_SCI9_Create
* Description  : This function initializes the SCI9 channel
* Arguments    : None
* Return Value : None
***********************************************************************************************************************/

void R_Config_SCI9_Create(void)
{
    /* Cancel SCI stop state */
    MSTP(SCI9) = 0U;

    /* Set interrupt priority */
    IPR(SCI9, RXI9) = _0F_SCI_PRIORITY_LEVEL15;
    IPR(SCI9, TXI9) = _0F_SCI_PRIORITY_LEVEL15;

    /* Clear the control register */
    SCI9.SCR.BYTE = 0x00U;

    /* Set clock enable */
    SCI9.SCR.BYTE = _00_SCI_INTERNAL_SCK_UNUSED;

    /* Clear the SIMR1.IICM, SPMR.CKPH, and CKPOL bit, and set SPMR */
    SCI9.SIMR1.BIT.IICM = 0U;
    SCI9.SPMR.BYTE = _00_SCI_RTS | _00_SCI_CLOCK_NOT_INVERTED | _00_SCI_CLOCK_NOT_DELAYED;

    /* Set control registers */
    SCI9.SMR.BYTE = _00_SCI_CLOCK_PCLK | _00_SCI_MULTI_PROCESSOR_DISABLE | _00_SCI_STOP_1 | _00_SCI_PARITY_DISABLE | 
                    _00_SCI_DATA_LENGTH_8 | _00_SCI_ASYNCHRONOUS_OR_I2C_MODE;
    SCI9.SCMR.BYTE = _00_SCI_SERIAL_MODE | _00_SCI_DATA_INVERT_NONE | _00_SCI_DATA_LSB_FIRST | 
                     _10_SCI_DATA_LENGTH_8_OR_7 | _62_SCI_SCMR_DEFAULT;
    SCI9.SEMR.BYTE = _00_SCI_BIT_MODULATION_DISABLE | _00_SCI_16_BASE_CLOCK | _00_SCI_NOISE_FILTER_DISABLE | 
                     _00_SCI_BAUDRATE_SINGLE | _80_SCI_FALLING_EDGE_START_BIT;

    /* Set bit rate */
    SCI9.BRR = 0xC2U;

    /* Set RXD9 pin */
    MPC.PB6PFS.BYTE = 0x0AU;
    PORTB.PMR.BYTE |= 0x40U;

    /* Set TXD9 pin */
    MPC.PB7PFS.BYTE = 0x0AU;
    PORTB.PODR.BYTE |= 0x80U;
    PORTB.PDR.BYTE |= 0x80U;

    R_Config_SCI9_Create_UserInit();
}

/***********************************************************************************************************************
* Function Name: R_Config_SCI9_Start
* Description  : This function starts the SCI9 channel
* Arguments    : None
* Return Value : None
***********************************************************************************************************************/

void R_Config_SCI9_Start(void)
{
    /* Clear interrupt flag */
    IR(SCI9, TXI9) = 0U;
    IR(SCI9, RXI9) = 0U;

    /* Enable SCI interrupt */
    IEN(SCI9, TXI9) = 1U;
    ICU.GENBL1.BIT.EN26 = 1U;
    IEN(SCI9, RXI9) = 1U;
    ICU.GENBL1.BIT.EN27 = 1U;
}

/***********************************************************************************************************************
* Function Name: R_Config_SCI9_Stop
* Description  : This function stop the SCI9 channel
* Arguments    : None
* Return Value : None
***********************************************************************************************************************/

void R_Config_SCI9_Stop(void)
{
    /* Set TXD9 pin */
    PORTB.PMR.BYTE &= 0x7FU;

    /* Disable serial transmit */
    SCI9.SCR.BIT.TE = 0U;

    /* Disable serial receive */
    SCI9.SCR.BIT.RE = 0U;

    /* Disable SCI interrupt */
    SCI9.SCR.BIT.TIE = 0U;
    SCI9.SCR.BIT.RIE = 0U;
    IEN(SCI9, TXI9) = 0U;
    ICU.GENBL1.BIT.EN26 = 0U;
    IR(SCI9, TXI9) = 0U;
    IEN(SCI9, RXI9) = 0U;
    ICU.GENBL1.BIT.EN27 = 0U;
    IR(SCI9, RXI9) = 0U;
}

/***********************************************************************************************************************
* Function Name: R_Config_SCI9_Serial_Receive
* Description  : This function receive SCI9data
* Arguments    : rx_buf -
*                    receive buffer pointer (Not used when receive data handled by DMAC/DTC)
*                rx_num -
*                    buffer size (Not used when receive data handled by DMAC/DTC)
* Return Value : status -
*                    MD_OK or MD_ARGERROR
***********************************************************************************************************************/

MD_STATUS R_Config_SCI9_Serial_Receive(uint8_t * const rx_buf, uint16_t rx_num)
{
    SCI9.SCR.BIT.RIE = 1U;
    SCI9.SCR.BIT.RE = 1U;

    return MD_OK;
}

/***********************************************************************************************************************
* Function Name: R_Config_SCI9_Serial_Send
* Description  : This function transmits SCI9 data
* Arguments    : tx_buf -
*                    transfer buffer pointer (Not used when transmit data handled by DMAC/DTC)
*                tx_num -
*                    buffer size (Not used when transmit data handled by DMAC/DTC)
* Return Value : status -
*                    MD_OK or MD_ARGERROR or MD_ERROR
***********************************************************************************************************************/

MD_STATUS R_Config_SCI9_Serial_Send(uint8_t * const tx_buf, uint16_t tx_num)
{
    SCI9.SCR.BYTE |= 0xA0U;
    /* Set TXD9 pin */
    PORTB.PMR.BYTE |= 0x80U;

    return MD_OK;
}

/* Start user code for adding. Do not edit comment generated here */
/* End user code. Do not edit comment generated here */
