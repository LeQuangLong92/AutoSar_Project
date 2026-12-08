#ifndef TEMPMON_H
#define TEMPMON_H

#include <stdint.h>
#include <stdbool.h>

void TempMon_Run10ms(void);
bool TempMon_CheckWarning(int16_t tempC);
void TempMon_TriggerDerating(int16_t tempC);
void TempMon_HandleDiag(uint16_t rawAdc);

#endif /* TEMPMON_H */
