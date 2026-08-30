
#include <stdio.h>
#include <stdlib.h>

#define KEY_SIZE 10

void KeyScheduler(unsigned char S[256], unsigned char *key)
{
    int j = 0;
    unsigned char temp;

    for (int i = 0; i < 256; i++)
        S[i] = i;

    for (int i = 0; i < 256; i++)
    {
        j = (j + S[i] + key[i % KEY_SIZE]) % 256;

        temp = S[i];
        S[i] = S[j];
        S[j] = temp;
    }
}

void DataDecryptor(unsigned char S[256], unsigned char *data, long size)
{
    int i = 0;
    int j = 0;
    unsigned char temp;

    for (long n = 0; n < size; n++)
    {
        i = (i + 1) % 256;
        j = (j + S[i]) % 256;

        temp = S[i];
        S[i] = S[j];
        S[j] = temp;

        data[n] ^= S[(S[i] + S[j]) % 256];
    }
}

int main()
{
    FILE *file;
    FILE *key_file;
    unsigned char *buffer;
    unsigned char key[KEY_SIZE];
    unsigned char S[256];

    key_file = fopen("key.txt", "rb");

    if (key_file == NULL)
    {
        printf("Error: key.txt not found!\n");
        return 1;
    }

    if (fread(key, 1, KEY_SIZE, key_file) != KEY_SIZE)
    {
        printf("Error: could not read key.txt!\n");
        fclose(key_file);
        return 1;
    }

    fclose(key_file);

    file = fopen("file.txt", "rb");

    if (file == NULL)
    {
        printf("Error: file.txt not found!\n");
        return 1;
    }

    fseek(file, 0, SEEK_END);
    long file_size = ftell(file);
    rewind(file);

    if (file_size < 1)
    {
        printf("Error: file.txt is empty!\n");
        fclose(file);
        return 1;
    }

    buffer = malloc(file_size);

    if (buffer == NULL)
    {
        printf("Error: memory allocation failed!\n");
        fclose(file);
        return 1;
    }

    if (fread(buffer, 1, file_size, file) != (size_t)file_size)
    {
        printf("Error: could not read file.txt!\n");
        free(buffer);
        fclose(file);
        return 1;
    }

    fclose(file);

    KeyScheduler(S, key);
    DataDecryptor(S, buffer, file_size);

    file = fopen("file.txt", "wb");

    if (file == NULL)
    {
        printf("Error: could not open file.txt for writing!\n");
        free(buffer);
        return 1;
    }

    if (fwrite(buffer, 1, file_size, file) != (size_t)file_size)
    {
        printf("Error: could not write decrypted file!\n");
        free(buffer);
        fclose(file);
        return 1;
    }

    fclose(file);

    free(buffer);

    printf("File decrypted successfully.\n");

    return 0;
}

