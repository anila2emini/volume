#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

typedef uint8_t BYTE;

int main(int argc, char *argv[])
{
    // Check for correct usage
    if (argc != 4)
    {
        printf("Usage: ./volume input.wav output.wav factor\n");
        return 1;
    }

    // Open input file
    FILE *inptr = fopen(argv[1], "r");
    if (inptr == NULL)
    {
        printf("Could not open input file.\n");
        return 1;
    }

    // Open output file
    FILE *outptr = fopen(argv[2], "w");
    if (outptr == NULL)
    {
        fclose(inptr);
        printf("Could not create output file.\n");
        return 1;
    }

    // Convert factor to float
    float factor = atof(argv[3]);

    // Copy header (first 44 bytes)
    BYTE header[44];
    fread(header, sizeof(BYTE), 44, inptr);
    fwrite(header, sizeof(BYTE), 44, outptr);

    // Read samples and scale volume
    int16_t sample;

    while (fread(&sample, sizeof(int16_t), 1, inptr))
    {
        sample = sample * factor;
        fwrite(&sample, sizeof(int16_t), 1, outptr);
    }

    fclose(inptr);
    fclose(outptr);

    return 0;
}