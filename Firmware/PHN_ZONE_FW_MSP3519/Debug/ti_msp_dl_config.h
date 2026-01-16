/*
 * Copyright (c) 2023, Texas Instruments Incorporated - http://www.ti.com
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 *
 * *  Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 *
 * *  Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 *
 * *  Neither the name of Texas Instruments Incorporated nor the names of
 *    its contributors may be used to endorse or promote products derived
 *    from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO,
 * THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR
 * PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR
 * CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL,
 * EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
 * PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS;
 * OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
 * WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR
 * OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE,
 * EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

/*
 *  ============ ti_msp_dl_config.h =============
 *  Configured MSPM0 DriverLib module declarations
 *
 *  DO NOT EDIT - This file is generated for the MSPM0G351X
 *  by the SysConfig tool.
 */
#ifndef ti_msp_dl_config_h
#define ti_msp_dl_config_h

#define CONFIG_MSPM0G351X
#define CONFIG_MSPM0G3519

#if defined(__ti_version__) || defined(__TI_COMPILER_VERSION__)
#define SYSCONFIG_WEAK __attribute__((weak))
#elif defined(__IAR_SYSTEMS_ICC__)
#define SYSCONFIG_WEAK __weak
#elif defined(__GNUC__)
#define SYSCONFIG_WEAK __attribute__((weak))
#endif

#include <ti/devices/msp/msp.h>
#include <ti/driverlib/driverlib.h>
#include <ti/driverlib/m0p/dl_core.h>

#ifdef __cplusplus
extern "C" {
#endif

/*
 *  ======== SYSCFG_DL_init ========
 *  Perform all required MSP DL initialization
 *
 *  This function should be called once at a point before any use of
 *  MSP DL.
 */


/* clang-format off */

#define POWER_STARTUP_DELAY                                                (16)


#define GPIO_HFXT_PORT                                                     GPIOA
#define GPIO_HFXIN_PIN                                             DL_GPIO_PIN_5
#define GPIO_HFXIN_IOMUX                                         (IOMUX_PINCM10)
#define GPIO_HFXOUT_PIN                                            DL_GPIO_PIN_6
#define GPIO_HFXOUT_IOMUX                                        (IOMUX_PINCM11)
#define CPUCLK_FREQ                                                     80000000
/* Defines for SYSPLL_ERR_01 Workaround */
/* Represent 1.000 as 1000 */
#define FLOAT_TO_INT_SCALE                                               (1000U)
#define FCC_EXPECTED_RATIO                                                  4000
#define FCC_UPPER_BOUND                       (FCC_EXPECTED_RATIO * (1 + 0.003))
#define FCC_LOWER_BOUND                       (FCC_EXPECTED_RATIO * (1 - 0.003))

bool SYSCFG_DL_SYSCTL_SYSPLL_init(void);


/* Defines for FAN1 */
#define FAN1_INST                                                          TIMG7
#define FAN1_INST_IRQHandler                                    TIMG7_IRQHandler
#define FAN1_INST_INT_IRQN                                      (TIMG7_INT_IRQn)
#define FAN1_INST_CLK_FREQ                                              80000000
/* GPIO defines for channel 1 */
#define GPIO_FAN1_C1_PORT                                                  GPIOA
#define GPIO_FAN1_C1_PIN                                           DL_GPIO_PIN_7
#define GPIO_FAN1_C1_IOMUX                                       (IOMUX_PINCM14)
#define GPIO_FAN1_C1_IOMUX_FUNC                      IOMUX_PINCM14_PF_TIMG7_CCP1
#define GPIO_FAN1_C1_IDX                                     DL_TIMER_CC_1_INDEX

/* Defines for FAN2 */
#define FAN2_INST                                                          TIMG6
#define FAN2_INST_IRQHandler                                    TIMG6_IRQHandler
#define FAN2_INST_INT_IRQN                                      (TIMG6_INT_IRQn)
#define FAN2_INST_CLK_FREQ                                              80000000
/* GPIO defines for channel 0 */
#define GPIO_FAN2_C0_PORT                                                  GPIOB
#define GPIO_FAN2_C0_PIN                                           DL_GPIO_PIN_2
#define GPIO_FAN2_C0_IOMUX                                       (IOMUX_PINCM15)
#define GPIO_FAN2_C0_IOMUX_FUNC                      IOMUX_PINCM15_PF_TIMG6_CCP0
#define GPIO_FAN2_C0_IDX                                     DL_TIMER_CC_0_INDEX

/* Defines for FAN3_4 */
#define FAN3_4_INST                                                        TIMA0
#define FAN3_4_INST_IRQHandler                                  TIMA0_IRQHandler
#define FAN3_4_INST_INT_IRQN                                    (TIMA0_INT_IRQn)
#define FAN3_4_INST_CLK_FREQ                                            80000000
/* GPIO defines for channel 0 */
#define GPIO_FAN3_4_C0_PORT                                                GPIOB
#define GPIO_FAN3_4_C0_PIN                                         DL_GPIO_PIN_3
#define GPIO_FAN3_4_C0_IOMUX                                     (IOMUX_PINCM16)
#define GPIO_FAN3_4_C0_IOMUX_FUNC                    IOMUX_PINCM16_PF_TIMA0_CCP0
#define GPIO_FAN3_4_C0_IDX                                   DL_TIMER_CC_0_INDEX
/* GPIO defines for channel 1 */
#define GPIO_FAN3_4_C1_PORT                                                GPIOB
#define GPIO_FAN3_4_C1_PIN                                         DL_GPIO_PIN_4
#define GPIO_FAN3_4_C1_IOMUX                                     (IOMUX_PINCM17)
#define GPIO_FAN3_4_C1_IOMUX_FUNC                    IOMUX_PINCM17_PF_TIMA0_CCP1
#define GPIO_FAN3_4_C1_IDX                                   DL_TIMER_CC_1_INDEX



/* Defines for TIMER_ISR */
#define TIMER_ISR_INST                                                   (TIMA1)
#define TIMER_ISR_INST_IRQHandler                               TIMA1_IRQHandler
#define TIMER_ISR_INST_INT_IRQN                                 (TIMA1_INT_IRQn)
#define TIMER_ISR_INST_LOAD_VALUE                                        (7999U)
/* Defines for TIMER */
#define TIMER_INST                                                      (TIMG12)
#define TIMER_INST_IRQHandler                                  TIMG12_IRQHandler
#define TIMER_INST_INT_IRQN                                    (TIMG12_INT_IRQn)
#define TIMER_INST_LOAD_VALUE                                      (3999999999U)
/* Defines for ADC_Trigger */
#define ADC_Trigger_INST                                                 (TIMG0)
#define ADC_Trigger_INST_IRQHandler                             TIMG0_IRQHandler
#define ADC_Trigger_INST_INT_IRQN                               (TIMG0_INT_IRQn)
#define ADC_Trigger_INST_LOAD_VALUE                                      (3999U)
#define ADC_Trigger_INST_PUB_0_CH                                            (1)
#define ADC_Trigger_INST_PUB_1_CH                                            (2)



/* Defines for UART_RS485 */
#define UART_RS485_INST                                                    UART7
#define UART_RS485_INST_FREQUENCY                                       40000000
#define UART_RS485_INST_IRQHandler                              UART7_IRQHandler
#define UART_RS485_INST_INT_IRQN                                  UART7_INT_IRQn
#define GPIO_UART_RS485_RX_PORT                                            GPIOA
#define GPIO_UART_RS485_TX_PORT                                            GPIOA
#define GPIO_UART_RS485_RX_PIN                                    DL_GPIO_PIN_24
#define GPIO_UART_RS485_TX_PIN                                    DL_GPIO_PIN_23
#define GPIO_UART_RS485_IOMUX_RX                                 (IOMUX_PINCM54)
#define GPIO_UART_RS485_IOMUX_TX                                 (IOMUX_PINCM53)
#define GPIO_UART_RS485_IOMUX_RX_FUNC                  IOMUX_PINCM54_PF_UART7_RX
#define GPIO_UART_RS485_IOMUX_TX_FUNC                  IOMUX_PINCM53_PF_UART7_TX
#define UART_RS485_BAUD_RATE                                              (9600)
#define UART_RS485_IBRD_40_MHZ_9600_BAUD                                   (260)
#define UART_RS485_FBRD_40_MHZ_9600_BAUD                                    (27)
/* Defines for UART_DEBUG */
#define UART_DEBUG_INST                                                    UART1
#define UART_DEBUG_INST_FREQUENCY                                       40000000
#define UART_DEBUG_INST_IRQHandler                              UART1_IRQHandler
#define UART_DEBUG_INST_INT_IRQN                                  UART1_INT_IRQn
#define GPIO_UART_DEBUG_RX_PORT                                            GPIOA
#define GPIO_UART_DEBUG_TX_PORT                                            GPIOA
#define GPIO_UART_DEBUG_RX_PIN                                    DL_GPIO_PIN_18
#define GPIO_UART_DEBUG_TX_PIN                                    DL_GPIO_PIN_17
#define GPIO_UART_DEBUG_IOMUX_RX                                 (IOMUX_PINCM40)
#define GPIO_UART_DEBUG_IOMUX_TX                                 (IOMUX_PINCM39)
#define GPIO_UART_DEBUG_IOMUX_RX_FUNC                  IOMUX_PINCM40_PF_UART1_RX
#define GPIO_UART_DEBUG_IOMUX_TX_FUNC                  IOMUX_PINCM39_PF_UART1_TX
#define UART_DEBUG_BAUD_RATE                                              (9600)
#define UART_DEBUG_IBRD_40_MHZ_9600_BAUD                                   (260)
#define UART_DEBUG_FBRD_40_MHZ_9600_BAUD                                    (27)




/* Defines for SPI_COMM */
#define SPI_COMM_INST                                                      SPI1
#define SPI_COMM_INST_IRQHandler                                SPI1_IRQHandler
#define SPI_COMM_INST_INT_IRQN                                    SPI1_INT_IRQn
#define GPIO_SPI_COMM_PICO_PORT                                           GPIOB
#define GPIO_SPI_COMM_PICO_PIN                                   DL_GPIO_PIN_15
#define GPIO_SPI_COMM_IOMUX_PICO                                (IOMUX_PINCM32)
#define GPIO_SPI_COMM_IOMUX_PICO_FUNC                IOMUX_PINCM32_PF_SPI1_PICO
#define GPIO_SPI_COMM_POCI_PORT                                           GPIOB
#define GPIO_SPI_COMM_POCI_PIN                                   DL_GPIO_PIN_14
#define GPIO_SPI_COMM_IOMUX_POCI                                (IOMUX_PINCM31)
#define GPIO_SPI_COMM_IOMUX_POCI_FUNC                IOMUX_PINCM31_PF_SPI1_POCI
/* GPIO configuration for SPI_COMM */
#define GPIO_SPI_COMM_SCLK_PORT                                           GPIOB
#define GPIO_SPI_COMM_SCLK_PIN                                   DL_GPIO_PIN_16
#define GPIO_SPI_COMM_IOMUX_SCLK                                (IOMUX_PINCM33)
#define GPIO_SPI_COMM_IOMUX_SCLK_FUNC                IOMUX_PINCM33_PF_SPI1_SCLK
#define GPIO_SPI_COMM_CS0_PORT                                            GPIOB
#define GPIO_SPI_COMM_CS0_PIN                                    DL_GPIO_PIN_13
#define GPIO_SPI_COMM_IOMUX_CS0                                 (IOMUX_PINCM30)
#define GPIO_SPI_COMM_IOMUX_CS0_FUNC                  IOMUX_PINCM30_PF_SPI1_CS0



/* Defines for ADC1 */
#define ADC1_INST                                                           ADC1
#define ADC1_INST_IRQHandler                                     ADC1_IRQHandler
#define ADC1_INST_INT_IRQN                                       (ADC1_INT_IRQn)
#define ADC1_ADCMEM_TEMP1_MCU                                 DL_ADC12_MEM_IDX_0
#define ADC1_ADCMEM_TEMP1_MCU_REF           DL_ADC12_REFERENCE_VOLTAGE_VDDA_VSSA
#define ADC1_ADCMEM_HUM1_MCU                                  DL_ADC12_MEM_IDX_1
#define ADC1_ADCMEM_HUM1_MCU_REF            DL_ADC12_REFERENCE_VOLTAGE_VDDA_VSSA
#define ADC1_ADCMEM_HUM2_MCU                                  DL_ADC12_MEM_IDX_2
#define ADC1_ADCMEM_HUM2_MCU_REF            DL_ADC12_REFERENCE_VOLTAGE_VDDA_VSSA
#define ADC1_ADCMEM_HUM3_MCU                                  DL_ADC12_MEM_IDX_3
#define ADC1_ADCMEM_HUM3_MCU_REF            DL_ADC12_REFERENCE_VOLTAGE_VDDA_VSSA
#define ADC1_ADCMEM_HUM4_MCU                                  DL_ADC12_MEM_IDX_4
#define ADC1_ADCMEM_HUM4_MCU_REF            DL_ADC12_REFERENCE_VOLTAGE_VDDA_VSSA
#define ADC1_INST_SUB_CH                                                     (2)
#define GPIO_ADC1_C0_PORT                                                  GPIOA
#define GPIO_ADC1_C0_PIN                                          DL_GPIO_PIN_15
#define GPIO_ADC1_IOMUX_C0                                       (IOMUX_PINCM37)
#define GPIO_ADC1_IOMUX_C0_FUNC                   (IOMUX_PINCM37_PF_UNCONNECTED)
#define GPIO_ADC1_C1_PORT                                                  GPIOA
#define GPIO_ADC1_C1_PIN                                          DL_GPIO_PIN_16
#define GPIO_ADC1_IOMUX_C1                                       (IOMUX_PINCM38)
#define GPIO_ADC1_IOMUX_C1_FUNC                   (IOMUX_PINCM38_PF_UNCONNECTED)
#define GPIO_ADC1_C4_PORT                                                  GPIOB
#define GPIO_ADC1_C4_PIN                                          DL_GPIO_PIN_17
#define GPIO_ADC1_IOMUX_C4                                       (IOMUX_PINCM43)
#define GPIO_ADC1_IOMUX_C4_FUNC                   (IOMUX_PINCM43_PF_UNCONNECTED)
#define GPIO_ADC1_C5_PORT                                                  GPIOB
#define GPIO_ADC1_C5_PIN                                          DL_GPIO_PIN_18
#define GPIO_ADC1_IOMUX_C5                                       (IOMUX_PINCM44)
#define GPIO_ADC1_IOMUX_C5_FUNC                   (IOMUX_PINCM44_PF_UNCONNECTED)
#define GPIO_ADC1_C6_PORT                                                  GPIOB
#define GPIO_ADC1_C6_PIN                                          DL_GPIO_PIN_19
#define GPIO_ADC1_IOMUX_C6                                       (IOMUX_PINCM45)
#define GPIO_ADC1_IOMUX_C6_FUNC                   (IOMUX_PINCM45_PF_UNCONNECTED)

/* Defines for ADC0 */
#define ADC0_INST                                                           ADC0
#define ADC0_INST_IRQHandler                                     ADC0_IRQHandler
#define ADC0_INST_INT_IRQN                                       (ADC0_INT_IRQn)
#define ADC0_ADCMEM_TEMP4_MCU                                 DL_ADC12_MEM_IDX_0
#define ADC0_ADCMEM_TEMP4_MCU_REF           DL_ADC12_REFERENCE_VOLTAGE_VDDA_VSSA
#define ADC0_ADCMEM_TEMP3_MCU                                 DL_ADC12_MEM_IDX_1
#define ADC0_ADCMEM_TEMP3_MCU_REF           DL_ADC12_REFERENCE_VOLTAGE_VDDA_VSSA
#define ADC0_ADCMEM_TEMP2_MCU                                 DL_ADC12_MEM_IDX_2
#define ADC0_ADCMEM_TEMP2_MCU_REF           DL_ADC12_REFERENCE_VOLTAGE_VDDA_VSSA
#define ADC0_INST_SUB_CH                                                     (1)
#define GPIO_ADC0_C8_PORT                                                  GPIOA
#define GPIO_ADC0_C8_PIN                                          DL_GPIO_PIN_12
#define GPIO_ADC0_IOMUX_C8                                       (IOMUX_PINCM34)
#define GPIO_ADC0_IOMUX_C8_FUNC                   (IOMUX_PINCM34_PF_UNCONNECTED)
#define GPIO_ADC0_C9_PORT                                                  GPIOA
#define GPIO_ADC0_C9_PIN                                          DL_GPIO_PIN_13
#define GPIO_ADC0_IOMUX_C9                                       (IOMUX_PINCM35)
#define GPIO_ADC0_IOMUX_C9_FUNC                   (IOMUX_PINCM35_PF_UNCONNECTED)
#define GPIO_ADC0_C12_PORT                                                 GPIOA
#define GPIO_ADC0_C12_PIN                                         DL_GPIO_PIN_14
#define GPIO_ADC0_IOMUX_C12                                      (IOMUX_PINCM36)
#define GPIO_ADC0_IOMUX_C12_FUNC                  (IOMUX_PINCM36_PF_UNCONNECTED)



/* Defines for CTRL_RL_L1: GPIOA.9 with pinCMx 20 on package pin 55 */
#define CTRL_RL_CTRL_RL_L1_PORT                                          (GPIOA)
#define CTRL_RL_CTRL_RL_L1_PIN                                   (DL_GPIO_PIN_9)
#define CTRL_RL_CTRL_RL_L1_IOMUX                                 (IOMUX_PINCM20)
/* Defines for CTRL_RL_L2: GPIOB.6 with pinCMx 23 on package pin 58 */
#define CTRL_RL_CTRL_RL_L2_PORT                                          (GPIOB)
#define CTRL_RL_CTRL_RL_L2_PIN                                   (DL_GPIO_PIN_6)
#define CTRL_RL_CTRL_RL_L2_IOMUX                                 (IOMUX_PINCM23)
/* Defines for CTRL_RL_L3: GPIOB.7 with pinCMx 24 on package pin 59 */
#define CTRL_RL_CTRL_RL_L3_PORT                                          (GPIOB)
#define CTRL_RL_CTRL_RL_L3_PIN                                   (DL_GPIO_PIN_7)
#define CTRL_RL_CTRL_RL_L3_IOMUX                                 (IOMUX_PINCM24)
/* Defines for CTRL_RL_L4: GPIOB.8 with pinCMx 25 on package pin 60 */
#define CTRL_RL_CTRL_RL_L4_PORT                                          (GPIOB)
#define CTRL_RL_CTRL_RL_L4_PIN                                   (DL_GPIO_PIN_8)
#define CTRL_RL_CTRL_RL_L4_IOMUX                                 (IOMUX_PINCM25)
/* Defines for DL_1_G: GPIOB.1 with pinCMx 13 on package pin 48 */
#define DL_DL_1_G_PORT                                                   (GPIOB)
#define DL_DL_1_G_PIN                                            (DL_GPIO_PIN_1)
#define DL_DL_1_G_IOMUX                                          (IOMUX_PINCM13)
/* Defines for DL_1_R: GPIOB.0 with pinCMx 12 on package pin 47 */
#define DL_DL_1_R_PORT                                                   (GPIOB)
#define DL_DL_1_R_PIN                                            (DL_GPIO_PIN_0)
#define DL_DL_1_R_IOMUX                                          (IOMUX_PINCM12)
/* Defines for DL_2_G: GPIOA.4 with pinCMx 9 on package pin 44 */
#define DL_DL_2_G_PORT                                                   (GPIOA)
#define DL_DL_2_G_PIN                                            (DL_GPIO_PIN_4)
#define DL_DL_2_G_IOMUX                                           (IOMUX_PINCM9)
/* Defines for DL_2_R: GPIOA.3 with pinCMx 8 on package pin 43 */
#define DL_DL_2_R_PORT                                                   (GPIOA)
#define DL_DL_2_R_PIN                                            (DL_GPIO_PIN_3)
#define DL_DL_2_R_IOMUX                                           (IOMUX_PINCM8)
/* Defines for DL_3_G: GPIOA.31 with pinCMx 6 on package pin 39 */
#define DL_DL_3_G_PORT                                                   (GPIOA)
#define DL_DL_3_G_PIN                                           (DL_GPIO_PIN_31)
#define DL_DL_3_G_IOMUX                                           (IOMUX_PINCM6)
/* Defines for DL_3_R: GPIOA.30 with pinCMx 5 on package pin 37 */
#define DL_DL_3_R_PORT                                                   (GPIOA)
#define DL_DL_3_R_PIN                                           (DL_GPIO_PIN_30)
#define DL_DL_3_R_IOMUX                                           (IOMUX_PINCM5)
/* Defines for DL_4_G: GPIOA.29 with pinCMx 4 on package pin 36 */
#define DL_DL_4_G_PORT                                                   (GPIOA)
#define DL_DL_4_G_PIN                                           (DL_GPIO_PIN_29)
#define DL_DL_4_G_IOMUX                                           (IOMUX_PINCM4)
/* Defines for DL_4_R: GPIOA.28 with pinCMx 3 on package pin 35 */
#define DL_DL_4_R_PORT                                                   (GPIOA)
#define DL_DL_4_R_PIN                                           (DL_GPIO_PIN_28)
#define DL_DL_4_R_IOMUX                                           (IOMUX_PINCM3)
/* Port definition for Pin Group RS485 */
#define RS485_PORT                                                       (GPIOB)

/* Defines for GPIO_DE: GPIOB.24 with pinCMx 52 on package pin 23 */
#define RS485_GPIO_DE_PIN                                       (DL_GPIO_PIN_24)
#define RS485_GPIO_DE_IOMUX                                      (IOMUX_PINCM52)
/* Defines for GPIO_RE: GPIOB.23 with pinCMx 51 on package pin 22 */
#define RS485_GPIO_RE_PIN                                       (DL_GPIO_PIN_23)
#define RS485_GPIO_RE_IOMUX                                      (IOMUX_PINCM51)
/* Defines for LOCK_STT_01: GPIOA.11 with pinCMx 22 on package pin 57 */
#define LOCK_STT_LOCK_STT_01_PORT                                        (GPIOA)
#define LOCK_STT_LOCK_STT_01_PIN                                (DL_GPIO_PIN_11)
#define LOCK_STT_LOCK_STT_01_IOMUX                               (IOMUX_PINCM22)
/* Defines for LOCK_STT_02: GPIOA.10 with pinCMx 21 on package pin 56 */
#define LOCK_STT_LOCK_STT_02_PORT                                        (GPIOA)
#define LOCK_STT_LOCK_STT_02_PIN                                (DL_GPIO_PIN_10)
#define LOCK_STT_LOCK_STT_02_IOMUX                               (IOMUX_PINCM21)
/* Defines for LOCK_STT_03: GPIOA.8 with pinCMx 19 on package pin 54 */
#define LOCK_STT_LOCK_STT_03_PORT                                        (GPIOA)
#define LOCK_STT_LOCK_STT_03_PIN                                 (DL_GPIO_PIN_8)
#define LOCK_STT_LOCK_STT_03_IOMUX                               (IOMUX_PINCM19)
/* Defines for LOCK_STT_04: GPIOB.5 with pinCMx 18 on package pin 53 */
#define LOCK_STT_LOCK_STT_04_PORT                                        (GPIOB)
#define LOCK_STT_LOCK_STT_04_PIN                                 (DL_GPIO_PIN_5)
#define LOCK_STT_LOCK_STT_04_IOMUX                               (IOMUX_PINCM18)
/* Port definition for Pin Group MCU_LED */
#define MCU_LED_PORT                                                     (GPIOB)

/* Defines for MCU_LED_1: GPIOB.25 with pinCMx 56 on package pin 27 */
#define MCU_LED_MCU_LED_1_PIN                                   (DL_GPIO_PIN_25)
#define MCU_LED_MCU_LED_1_IOMUX                                  (IOMUX_PINCM56)
/* Defines for MCU_LED_2: GPIOB.10 with pinCMx 27 on package pin 62 */
#define MCU_LED_MCU_LED_2_PIN                                   (DL_GPIO_PIN_10)
#define MCU_LED_MCU_LED_2_IOMUX                                  (IOMUX_PINCM27)
/* Defines for MCU_RL1: GPIOA.22 with pinCMx 47 on package pin 18 */
#define MCU_RL_MCU_RL1_PORT                                              (GPIOA)
#define MCU_RL_MCU_RL1_PIN                                      (DL_GPIO_PIN_22)
#define MCU_RL_MCU_RL1_IOMUX                                     (IOMUX_PINCM47)
/* Defines for MCU_RL2: GPIOA.21 with pinCMx 46 on package pin 17 */
#define MCU_RL_MCU_RL2_PORT                                              (GPIOA)
#define MCU_RL_MCU_RL2_PIN                                      (DL_GPIO_PIN_21)
#define MCU_RL_MCU_RL2_IOMUX                                     (IOMUX_PINCM46)
/* Defines for MCU_RL3: GPIOB.12 with pinCMx 29 on package pin 64 */
#define MCU_RL_MCU_RL3_PORT                                              (GPIOB)
#define MCU_RL_MCU_RL3_PIN                                      (DL_GPIO_PIN_12)
#define MCU_RL_MCU_RL3_IOMUX                                     (IOMUX_PINCM29)
/* Defines for MCU_RL4: GPIOB.11 with pinCMx 28 on package pin 63 */
#define MCU_RL_MCU_RL4_PORT                                              (GPIOB)
#define MCU_RL_MCU_RL4_PIN                                      (DL_GPIO_PIN_11)
#define MCU_RL_MCU_RL4_IOMUX                                     (IOMUX_PINCM28)


/* Defines for CAN_CHG_BAT */
#define CAN_CHG_BAT_INST                                                  CANFD1
#define GPIO_CAN_CHG_BAT_CAN_TX_PORT                                       GPIOB
#define GPIO_CAN_CHG_BAT_CAN_TX_PIN                               DL_GPIO_PIN_21
#define GPIO_CAN_CHG_BAT_IOMUX_CAN_TX                            (IOMUX_PINCM49)
#define GPIO_CAN_CHG_BAT_IOMUX_CAN_TX_FUNC           IOMUX_PINCM49_PF_CANFD1_CANTX
#define GPIO_CAN_CHG_BAT_CAN_RX_PORT                                       GPIOB
#define GPIO_CAN_CHG_BAT_CAN_RX_PIN                               DL_GPIO_PIN_22
#define GPIO_CAN_CHG_BAT_IOMUX_CAN_RX                            (IOMUX_PINCM50)
#define GPIO_CAN_CHG_BAT_IOMUX_CAN_RX_FUNC           IOMUX_PINCM50_PF_CANFD1_CANRX


/* Defines for CAN_CHG_BAT MCAN RAM configuration */
#define CAN_CHG_BAT_INST_MCAN_STD_ID_FILT_START_ADDR     (0)
#define CAN_CHG_BAT_INST_MCAN_STD_ID_FILTER_NUM          (1)
#define CAN_CHG_BAT_INST_MCAN_EXT_ID_FILT_START_ADDR     (48)
#define CAN_CHG_BAT_INST_MCAN_EXT_ID_FILTER_NUM          (1)
#define CAN_CHG_BAT_INST_MCAN_TX_BUFF_START_ADDR         (148)
#define CAN_CHG_BAT_INST_MCAN_TX_BUFF_SIZE               (2)
#define CAN_CHG_BAT_INST_MCAN_FIFO_1_START_ADDR          (192)
#define CAN_CHG_BAT_INST_MCAN_FIFO_1_NUM                 (2)
#define CAN_CHG_BAT_INST_MCAN_TX_EVENT_START_ADDR        (164)
#define CAN_CHG_BAT_INST_MCAN_TX_EVENT_SIZE              (2)
#define CAN_CHG_BAT_INST_MCAN_EXT_ID_AND_MASK            (0x1FFFFFFFU)
#define CAN_CHG_BAT_INST_MCAN_RX_BUFF_START_ADDR         (208)
#define CAN_CHG_BAT_INST_MCAN_FIFO_0_START_ADDR          (172)
#define CAN_CHG_BAT_INST_MCAN_FIFO_0_NUM                 (3)

/* Defines for CAN_GW */
#define CAN_GW_INST                                                       CANFD0
#define GPIO_CAN_GW_CAN_TX_PORT                                            GPIOA
#define GPIO_CAN_GW_CAN_TX_PIN                                    DL_GPIO_PIN_26
#define GPIO_CAN_GW_IOMUX_CAN_TX                                 (IOMUX_PINCM59)
#define GPIO_CAN_GW_IOMUX_CAN_TX_FUNC              IOMUX_PINCM59_PF_CANFD0_CANTX
#define GPIO_CAN_GW_CAN_RX_PORT                                            GPIOA
#define GPIO_CAN_GW_CAN_RX_PIN                                    DL_GPIO_PIN_27
#define GPIO_CAN_GW_IOMUX_CAN_RX                                 (IOMUX_PINCM60)
#define GPIO_CAN_GW_IOMUX_CAN_RX_FUNC              IOMUX_PINCM60_PF_CANFD0_CANRX


/* Defines for CAN_GW MCAN RAM configuration */
#define CAN_GW_INST_MCAN_STD_ID_FILT_START_ADDR     (0)
#define CAN_GW_INST_MCAN_STD_ID_FILTER_NUM          (1)
#define CAN_GW_INST_MCAN_EXT_ID_FILT_START_ADDR     (48)
#define CAN_GW_INST_MCAN_EXT_ID_FILTER_NUM          (1)
#define CAN_GW_INST_MCAN_TX_BUFF_START_ADDR         (148)
#define CAN_GW_INST_MCAN_TX_BUFF_SIZE               (2)
#define CAN_GW_INST_MCAN_FIFO_1_START_ADDR          (192)
#define CAN_GW_INST_MCAN_FIFO_1_NUM                 (2)
#define CAN_GW_INST_MCAN_TX_EVENT_START_ADDR        (164)
#define CAN_GW_INST_MCAN_TX_EVENT_SIZE              (2)
#define CAN_GW_INST_MCAN_EXT_ID_AND_MASK            (0x1FFFFFFFU)
#define CAN_GW_INST_MCAN_RX_BUFF_START_ADDR         (208)
#define CAN_GW_INST_MCAN_FIFO_0_START_ADDR          (172)
#define CAN_GW_INST_MCAN_FIFO_0_NUM                 (3)





/* clang-format on */

void SYSCFG_DL_init(void);
void SYSCFG_DL_initPower(void);
void SYSCFG_DL_GPIO_init(void);
void SYSCFG_DL_SYSCTL_init(void);

bool SYSCFG_DL_SYSCTL_SYSPLL_init(void);
void SYSCFG_DL_FAN1_init(void);
void SYSCFG_DL_FAN2_init(void);
void SYSCFG_DL_FAN3_4_init(void);
void SYSCFG_DL_TIMER_ISR_init(void);
void SYSCFG_DL_TIMER_init(void);
void SYSCFG_DL_ADC_Trigger_init(void);
void SYSCFG_DL_UART_RS485_init(void);
void SYSCFG_DL_UART_DEBUG_init(void);
void SYSCFG_DL_SPI_COMM_init(void);
void SYSCFG_DL_ADC1_init(void);
void SYSCFG_DL_ADC0_init(void);

void SYSCFG_DL_CAN_CHG_BAT_init(void);
void SYSCFG_DL_CAN_GW_init(void);

bool SYSCFG_DL_saveConfiguration(void);
bool SYSCFG_DL_restoreConfiguration(void);

#ifdef __cplusplus
}
#endif

#endif /* ti_msp_dl_config_h */
