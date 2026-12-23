/**
  ******************************************************************************
  * @file    low_power.h
  * @author  Frederic Pillon
  * @brief   Header for Low Power module
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; COPYRIGHT(c) 2020 STMicroelectronics</center></h2>
  *
  * Redistribution and use in source and binary forms, with or without modification,
  * are permitted provided that the following conditions are met:
  *   1. Redistributions of source code must retain the above copyright notice,
  *      this list of conditions and the following disclaimer.
  *   2. Redistributions in binary form must reproduce the above copyright notice,
  *      this list of conditions and the following disclaimer in the documentation
  *      and/or other materials provided with the distribution.
  *   3. Neither the name of STMicroelectronics nor the names of its contributors
  *      may be used to endorse or promote products derived from this software
  *      without specific prior written permission.
  *
  * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
  * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
  * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
  * DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE
  * FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
  * DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR
  * SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER
  * CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY,
  * OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
  * OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
  *
  ******************************************************************************
  */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __LOW_POWER_H
#define __LOW_POWER_H

/* Includes ------------------------------------------------------------------*/
#include "api/Common.h"
#include "stm32_def.h"
#include "uart.h"

#if !defined(HAL_PWR_MODULE_ONLY) && \
    (defined(HAL_PWR_MODULE_ENABLED) || (defined(USE_HAL_PWR_MODULE) && (USE_HAL_PWR_MODULE == 1)))

#ifdef __cplusplus
extern "C" {
#endif

/* Exported types ------------------------------------------------------------*/
/* Exported constants --------------------------------------------------------*/
/* Exported macro ------------------------------------------------------------*/
/* Exported functions ------------------------------------------------------- */

/**
  * @brief  Initialize low power mode: clear the wakeup flags and, if available,
  *         select HSI as system clock source after wakeup from Stop mode.
  */
void LowPower_init();

/**
  * @brief  Configure a pin as wakeup source if compatible.
  * @param  pin: pin to configure
  * @param  mode: pin mode (edge or state). It must be supported by the wakeup pin.
  */
void LowPower_EnableWakeUpPin(pin_size_t pin, PinStatus mode);

/**
  * @brief  Configure the UART as a wakeup source. See the datasheet to check
  *         with which low power mode the UART is compatible.
  * @param  serial: pointer to serial
  * @param  callback: function called when the chip leaves the low power mode
  */
void LowPower_EnableWakeUpUart(serial_t *serial, voidFuncPtr callback);

/**
  * @brief  Enter Sleep mode.
  * @param  regulator: regulator state in Sleep mode (`PWR_MAINREGULATOR_ON` or
  *         `PWR_LOWPOWERREGULATOR_ON`), ignored on the series without this choice
  */
void LowPower_sleep(uint32_t regulator);

/**
  * @brief  Enter Stop mode.
  * @param  obj: pointer to the serial used as wakeup source, or NULL
  */
void LowPower_stop(serial_t *obj);

/**
  * @brief  Enter Standby mode. The board resets when it leaves this mode.
  * @note   Does nothing on STM32WB0x and STM32WL3x.
  */
void LowPower_standby();

/**
  * @brief  Enter Shutdown mode, or Standby mode if Shutdown is not available.
  *         The board resets when it leaves this mode.
  * @param  isRTC: true if the RTC is configured. Shutdown mode then requires LSE,
  *         otherwise Standby mode is used.
  */
void LowPower_shutdown(bool isRTC);

/**
  * @brief  Configure the system clock and the peripheral clocks after wakeup from
  *         Stop mode.
  * @note   Weak function which can be redefined at the sketch level.
  *         By default, it calls configIPClock() then SystemClock_Config().
  */
void SystemClock_ConfigFromStop(void);
#ifdef __cplusplus
}
#endif

#endif /* !HAL_PWR_MODULE_ONLY && ( HAL_PWR_MODULE_ENABLED  || USE_HAL_PWR_MODULE...) */

#endif /* __LOW_POWER_H */
