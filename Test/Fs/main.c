#include "stdio.h"
#include "Crc.h"

int main(int argCnt, char **argVal)
{
    uint8_t inVal[] = {0};
    
    printf("fsCrcCalc(inVal, sizeof(inVal)) = 0x%x\n", fsCrcCalc(inVal, sizeof(inVal)));
    return 0;
}