#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 255

void processe(char *input, char *output, char *key);
void remove_tale(char *str);

int main(void)
{
    char input_path[MAX] = "";
    char output_path[MAX] = "";
    char password[MAX] = "";

    // Gets input file path from user
    while (strlen(input_path) == 0)
    {
        printf("Intet input path:");
        if (fgets(input_path, sizeof(input_path), stdin) != NULL)
        {
            remove_tale(input_path);
        }
    }

    // Gets output file path from user
    while (strlen(output_path) == 0)
    {
        printf("Intet output path:");
        if (fgets(output_path, sizeof(output_path), stdin) != NULL)
        {
            remove_tale(output_path);
        }
    }

    // Gets password key from user
    while (strlen(password) == 0)
    {
        printf("Intet password:");
        if (fgets(password, sizeof(password), stdin) != NULL)
        {
            remove_tale(password);
        }
    }

    processe(input_path, output_path, password);

    return EXIT_SUCCESS;
}

// Removes the new line (\n) from fgets
void remove_tale(char *str)
{
    size_t len = strlen(str);
    if (len > 0 && str[len - 1] == '\n')
    {
        str[len - 1] = '\0';
    }
}

// Processe the input to encode or decode it
void processe(char *input, char *output, char *key)
{
    FILE *input_file = fopen(input, "rb");
    if (input_file == NULL)
    {
        printf("Error: Input file did not open correctly!\n");
        exit(EXIT_FAILURE);
    }

    FILE *output_file = fopen(output, "wb");
    if (output_file == NULL)
    {
        printf("Error: Output file did not open correctly!\n");
        fclose(input_file);
        exit(EXIT_FAILURE);
    }

    size_t keylen = strlen(key);
    if (keylen == 0)
    {
        printf("Error: password cannot be empty!\n");
        fclose(input_file);
        fclose(output_file);
        exit(EXIT_FAILURE);
    }
    size_t index = 0;
    int current;

    while ((current = fgetc(input_file)) != EOF)
    {
        unsigned char processed = (unsigned char) current ^ key[index];
        fputc(processed, output_file);

        if (index < (keylen - 1))
        {
            index++;
        }
        else
        {
            index = 0;
        }
    }

    printf("Successfully encoded %s to %s", input, output);

    fclose(input_file);
    fclose(output_file);
}