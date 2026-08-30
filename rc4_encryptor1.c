
#include <stdio.h>
#include <stdlib.h>

#define KEY_SIZE 10

void keyScheduler(unsigned char S[256], unsigned char *key)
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

void DataEncryptor(unsigned char S[256], unsigned char *data, long size)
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

    
    file = fopen("file.txt", "rb");

    if (file == NULL)
    {
        printf("Error: file.txt not found!\n");
        return 1;
    }

    
    fseek(file, 0, SEEK_END);
    long file_size = ftell(file);
    rewind(file);

    if (file_size < KEY_SIZE)
    {
        printf("Error: file must contain at least 10 bytes!\n");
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
        printf("Error: could not read file!\n");
        free(buffer);
        fclose(file);
        return 1;
    }

    fclose(file);

    
    for (int i = 0; i < KEY_SIZE; i++)
        key[i] = buffer[i];

    
    key_file = fopen("key.txt", "wb");

    if (key_file == NULL)
    {
        printf("Error: could not create key.txt!\n");
        free(buffer);
        return 1;
    }

    fwrite(key, 1, KEY_SIZE, key_file);
    fclose(key_file);

    
    keyScheduler(S, key);

   
    DataEncryptor(S, buffer, file_size);

    
    file = fopen("file.txt", "wb");

    if (file == NULL)
    {
        printf("Error: could not open file.txt for writing!\n");
        free(buffer);
        return 1;
    }

    fwrite(buffer, 1, file_size, file);
    fclose(file);

    free(buffer);

    printf("File encrypted successfully.\n");

    return 0;
}

