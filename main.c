
#include <stdio.h>

#include "wav.h"

int main() 
{

    wavHeader header;
    FILE *config = fopen("wavHeader.txt", "r");
    writeHeader(config, &header);



    return 0;
}
