/**********************************************************************************************************************
 * DISCLAIMER
 * This software is supplied by Renesas Electronics Corporation and is only intended for use with Renesas products. No
 * other uses are authorized. This software is owned by Renesas Electronics Corporation and is protected under all
 * applicable laws, including copyright laws.
 * THIS SOFTWARE IS PROVIDED "AS IS" AND RENESAS MAKES NO WARRANTIES REGARDING
 * THIS SOFTWARE, WHETHER EXPRESS, IMPLIED OR STATUTORY, INCLUDING BUT NOT LIMITED TO WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NON-INFRINGEMENT. ALL SUCH WARRANTIES ARE EXPRESSLY DISCLAIMED. TO THE MAXIMUM
 * EXTENT PERMITTED NOT PROHIBITED BY LAW, NEITHER RENESAS ELECTRONICS CORPORATION NOR ANY OF ITS AFFILIATED COMPANIES
 * SHALL BE LIABLE FOR ANY DIRECT, INDIRECT, SPECIAL, INCIDENTAL OR CONSEQUENTIAL DAMAGES FOR ANY REASON RELATED TO
 * THIS SOFTWARE, EVEN IF RENESAS OR ITS AFFILIATES HAVE BEEN ADVISED OF THE POSSIBILITY OF SUCH DAMAGES.
 * Renesas reserves the right, without notice, to make changes to this software and to discontinue the availability of
 * this software. By using this software, you agree to the additional terms and conditions found by accessing the
 * following link:
 * http://www.renesas.com/disclaimer
 *
 * Copyright (C) 2020 Renesas Electronics Corporation. All rights reserved.
 *********************************************************************************************************************/
/***********************************************************************/
/*                                                                     */
/*  FILE        :Main.c or Main.cpp                                    */
/*  DATE        :Tue, Oct 31, 2006                                     */
/*  DESCRIPTION :Main Program                                          */
/*  CPU TYPE    :                                                      */
/*                                                                     */
/*  NOTE:THIS IS A TYPICAL EXAMPLE.                                    */
/*                                                                     */
/***********************************************************************/
/***********************************************************************
*
*  FILE        : MD_RX65NEDDFP_UART_DMA_0112.c
*  DATE        : 2025-01-12
*  DESCRIPTION : Main Program
*
*  NOTE:THIS IS A TYPICAL EXAMPLE.
*
***********************************************************************/
#include "r_smc_entry.h"
#include <stdio.h>
#include <string.h>
/* Global variable for changing CMT0 interval */
volatile uint16_t interval_level = 5;
/* String used to print message at PC terminal */
static char print_str[80];

/* Flag used to detect whether data is received from PC terminal */
extern volatile uint8_t g_rx_flag_dmac;
/* Global variable used for storing data received from PC terminal */
extern volatile uint8_t g_rx_char_dmac;

void main(void);

void main(void)
{

	/* Start CMT0 counter operation */
	R_Config_CMT0_Start();
	/* Set SCI9 receive buffer address and enable receive interrupt */
	R_Config_SCI9_Serial_Receive(NULL, 0);
	/* Enable DMAC0 operation */
	R_Config_DMAC0_Start();
	/* Enable SCI9 operation */
	R_Config_SCI9_Start();
	/* Print instruction onto PC terminal */
	sprintf(print_str, "\r\n Press keyboard to control the blinking rate of LED2 (not case sensitive)\r\n");
	R_DMAC1_AsyncTransmit((uint8_t *) print_str, (uint16_t) strlen(print_str));
	sprintf(print_str, "\r\n a ----> Slower\n");
	R_DMAC1_AsyncTransmit((uint8_t *) print_str, (uint16_t) strlen(print_str));
	sprintf(print_str, "\r\n b ----> Faster\n");
	R_DMAC1_AsyncTransmit((uint8_t *) print_str, (uint16_t) strlen(print_str));
	while (1U)
	{
	/* Get new blink interval level from PC terminal */
	if (g_rx_flag_dmac == 1U)
	{
	/* Instruction to slow down blinking rate is received */
	if (('A' == g_rx_char_dmac) || ('a' == g_rx_char_dmac))
	{
	R_Config_SCI9_Serial_Receive(NULL, 0);
	/* Notify the character received and inform next action */
	sprintf(print_str, "\r\n Character 'a' or 'A' is received. LED2 will blink at slower rate.\r\n");
	R_DMAC1_AsyncTransmit((uint8_t *) print_str, (uint16_t) strlen(print_str));
	/* Get new blink interval level. Maximum level is 9. */
	if (interval_level < 10)
	{
	interval_level++;
	}
	else
	{
	sprintf(print_str, "\r\n This is minimum. Please press 'b' or 'B' to blink faster. \r\n");
	R_DMAC1_AsyncTransmit((uint8_t *) print_str, (uint16_t) strlen(print_str));
	}
	}
	/* Instruction to increase blinking rate is received */
	else if (('B' == g_rx_char_dmac) || ('b' == g_rx_char_dmac))
	{
	R_Config_SCI9_Serial_Receive(NULL, 0);
	/* Notify the character received and inform next action */
	sprintf(print_str, "\r\n Character 'b' or 'B' is received. LED2 will blink at faster rate.\r\n");
	R_DMAC1_AsyncTransmit((uint8_t *) print_str, (uint16_t) strlen(print_str));
	/* Get new blink interval level. Minimum level is 1 */
	if (interval_level > 1)
	{
	interval_level--;
	}
	else
	{
	sprintf(print_str, "\r\n This is maximum. Please press 'a' or 'A' to blink slower. \r\n");
	R_DMAC1_AsyncTransmit((uint8_t *) print_str, (uint16_t) strlen(print_str));
	}
	} else
	{
	/* Do nothing */
	}
	/* Change blinking rate */
	CMT0.CMCOR = (uint16_t) (5000 * interval_level);
	/* Reset SCI8 reception flag*/
	g_rx_flag_dmac = 0U;
	}
	else
	{
	/* Do nothing */
	}
	}
}

