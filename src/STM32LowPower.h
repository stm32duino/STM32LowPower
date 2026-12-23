/**
******************************************************************************
* @file    STM32LowPower.h
* @author  Frederic Pillon
* @brief   Provides a STM32 Low Power interface with Arduino
*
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

#ifndef _STM32_LOW_POWER_H_
#define _STM32_LOW_POWER_H_

#include <Arduino.h>
#if defined(STM32_CORE_VERSION) && (STM32_CORE_VERSION  <= 0x020C0000)
  #error "This library is not compatible with core version used. Please update the core."
#endif
#include "low_power.h"

// Check if PWR HAL is enabled
#if (!defined(HAL_PWR_MODULE_ENABLED) && (!defined(USE_HAL_PWR_MODULE) || \
    (defined(USE_HAL_PWR_MODULE) && (USE_HAL_PWR_MODULE == 0))))
#error "HAL PWR module is not enabled."
#endif

#include "STM32RTC.h"

/** @brief Selects the low power mode targeted by a wakeup source. */
enum LP_Mode : uint8_t {
  IDLE_MODE,       ///< Mode entered by STM32LowPower::idle().
  SLEEP_MODE,      ///< Mode entered by STM32LowPower::sleep().
  DEEP_SLEEP_MODE, ///< Mode entered by STM32LowPower::deepSleep().
  SHUTDOWN_MODE    ///< Mode entered by STM32LowPower::shutdown().
};

/**
 * @brief Manages the low power modes of the STM32 and their wakeup sources.
 *
 * Use the global @ref LowPower instance. Call begin() first, then configure the
 * wakeup sources, then enter a low power mode.
 */
class STM32LowPower {
  public:
    /** @brief Creates the controller. Use the global @ref LowPower instance. */
    STM32LowPower();

    /**
     * @brief Initializes the low power management.
     * @note Must be called at least once before entering a low power mode.
     */
    void begin(void);

    /**
     * @brief Enters idle mode (STM32 Sleep mode with the main regulator).
     *
     * Returns when an interrupt occurs or when the delay expires.
     * @param ms Delay in milliseconds before the RTC alarm wakes up the device.
     *           With 0 (default), no alarm is programmed by this call.
     */
    void idle(uint32_t ms = 0);
    /**
     * @brief Enters idle mode. Same as idle(uint32_t).
     * @param ms Delay in milliseconds before the RTC alarm wakes up the device.
     */
    void idle(int ms)
    {
      idle((uint32_t)ms);
    }

    /**
     * @brief Enters sleep mode (STM32 Sleep mode with the low-power regulator,
     *        if available).
     *
     * Returns when an interrupt occurs or when the delay expires.
     * @param ms Delay in milliseconds before the RTC alarm wakes up the device.
     *           With 0 (default), no alarm is programmed by this call.
     */
    void sleep(uint32_t ms = 0);
    /**
     * @brief Enters sleep mode. Same as sleep(uint32_t).
     * @param ms Delay in milliseconds before the RTC alarm wakes up the device.
     */
    void sleep(int ms)
    {
      sleep((uint32_t)ms);
    }

    /**
     * @brief Enters deep sleep mode (STM32 Stop mode).
     *
     * Returns when a wakeup source is triggered or when the delay expires. The
     * clocks are then restored by SystemClock_ConfigFromStop().
     * @param ms Delay in milliseconds before the RTC alarm wakes up the device.
     *           With 0 (default), no alarm is programmed by this call.
     * @note The RTC alarm requires LSE or LSI as RTC clock source: LSI is
     *       selected if another source is configured.
     * @note STM32WB0x and STM32WL3x restart when they leave this mode.
     */
    void deepSleep(uint32_t ms = 0);
    /**
     * @brief Enters deep sleep mode. Same as deepSleep(uint32_t).
     * @param ms Delay in milliseconds before the RTC alarm wakes up the device.
     */
    void deepSleep(int ms)
    {
      deepSleep((uint32_t)ms);
    }
#if defined(STM32WB0x)  || defined(STM32WL3x)
    /**
     * @brief Enters shutdown mode.
     * @note Only the reset pin wakes up the device, which then restarts.
     */
    void shutdown(void);
#else
    /**
     * @brief Enters shutdown mode (STM32 Shutdown mode, or Standby mode if
     *        Shutdown is not available).
     *
     * The board restarts when it leaves this mode.
     * @param ms Delay in milliseconds before the RTC alarm wakes up the device.
     *           With 0 (default), no alarm is programmed by this call.
     * @note The RTC alarm requires LSE or LSI as RTC clock source. On the series
     *       that define `PWR_CR1_LPMS`, LSE is required.
     * @note On STM32WB0x and STM32WL3x, this function takes no parameter and only
     *       the reset pin wakes up the device.
     */
    void shutdown(uint32_t ms = 0);
    /**
     * @brief Enters shutdown mode. Same as shutdown(uint32_t).
     * @param ms Delay in milliseconds before the RTC alarm wakes up the device.
     */
    void shutdown(int ms)
    {
      shutdown((uint32_t)ms);
    }
#endif
    /**
     * @brief Attaches an interrupt to a pin and uses it as a wakeup source.
     * @param pin Pin number.
     * @param callback Function called when the interrupt occurs.
     * @param mode Interrupt mode: HIGH, LOW, RISING, FALLING or CHANGE.
     * @param LowPowerMode Low power mode to wake up from. The wakeup pin
     *        capability, if the pin has it, is enabled only for SHUTDOWN_MODE
     *        (default), and also for DEEP_SLEEP_MODE on STM32WB0x and STM32WL3x.
     */
    void attachInterruptWakeup(pin_size_t pin, voidFuncPtr callback, PinStatus mode, LP_Mode LowPowerMode = SHUTDOWN_MODE);

    /**
     * @brief Uses a serial interface as a wakeup source.
     * @param serial Pointer to the serial interface. Ignored if NULL.
     * @param callback Function called when the device leaves the low power mode.
     * @note The clock source of the serial interface is changed to HSI.
     * @note See the datasheet for the low power modes supported by the U(S)ART.
     *       Not supported on STM32WB0x and STM32WL3x.
     */
    void enableWakeupFrom(Uart *serial, voidFuncPtr callback);
    /**
     * @brief Uses the RTC alarm as a wakeup source.
     * @param rtc Pointer to the RTC. Can be NULL as STM32RTC is a singleton.
     * @param callback Function called when the RTC alarm occurs.
     * @param data Optional pointer passed to the callback (default NULL).
     */
    void enableWakeupFrom(STM32RTC *rtc, voidFuncPtrParam callback, void *data = NULL);

  private:
    bool _configured;     // Low Power mode initialization status
    serial_t *_serial;    // Serial for wakeup from deep sleep
    bool _rtc_wakeup;     // Is RTC wakeup?
    void programRtcWakeUp(uint32_t ms, LP_Mode lp_mode);
    void setAlarmTime(uint32_t ms, STM32RTC &rtc);

};

/** @brief Global low power controller. */
extern STM32LowPower LowPower;

#endif // _STM32_LOW_POWER_H_
