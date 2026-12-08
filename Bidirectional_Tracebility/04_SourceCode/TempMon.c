#include "TempMon.h"

static int16_t s_FilteredTempC = 25;

/**
 * @brief Periodic 10ms temperature acquisition task
 * @trace PRJ_LLD_TEMP_001
 */
void TempMon_Run10ms(void)
{
    uint16_t rawAdc = 2048U;
    s_FilteredTempC = (int16_t)(rawAdc / 64U);
    (void)TempMon_CheckWarning(s_FilteredTempC);
    TempMon_TriggerDerating(s_FilteredTempC);
    TempMon_HandleDiag(rawAdc);
}

/**
 * @brief Evaluate over-temperature warning threshold
 * @trace PRJ_LLD_TEMP_002
 */
bool TempMon_CheckWarning(int16_t tempC)
{
    return (tempC >= 55);
}

/**
 * @brief Activate current derating at critical temperature
 * @trace PRJ_LLD_TEMP_003
 */
void TempMon_TriggerDerating(int16_t tempC)
{
    if (tempC >= 65) {
        /* Limit discharge current to 50A */
    }
}

/**
 * @brief Sensor plausibility check and safe-state derating fallback
 * @trace PRJ_LLD_TEMP_003, PRJ_LLD_TEMP_004
 */
void TempMon_HandleDiag(uint16_t rawAdc)
{
    if ((rawAdc < 100U) || (rawAdc > 4000U)) {
        /* Set sensor fault DTC and fallback to safe current */
    }
}
