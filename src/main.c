#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 255

bool processe(char *input, char *output, char *key);
void remove_tale(char *str);
void print_exit(void);

int main(int argc, char *argv[])
{
    char input_path[MAX] = "";
    char output_path[MAX] = "";
    char password[MAX] = "";

    if (argc == 4)
    {
        snprintf(input_path, sizeof(input_path), "%s", argv[1]);
        snprintf(output_path, sizeof(output_path), "%s", argv[2]);
        snprintf(password, sizeof(password), "%s", argv[3]);
    }
    else if (argc == 1)
    {

        printf("\n=================================\n");
        printf("|           XOR-Cipher          |\n");
        printf("=================================\n");
        printf("\n");

        // Gets input file path from user
        while (strlen(input_path) == 0)
        {
            printf("Enter input path:");
            if (fgets(input_path, sizeof(input_path), stdin) != NULL)
            {
                remove_tale(input_path);
            }
        }

        // Gets output file path from user
        while (strlen(output_path) == 0)
        {
            printf("Enter output path:");
            if (fgets(output_path, sizeof(output_path), stdin) != NULL)
            {
                remove_tale(output_path);
            }
        }

        // Gets password key from user
        while (strlen(password) == 0)
        {
            printf("Enter password:");
            if (fgets(password, sizeof(password), stdin) != NULL)
            {
                remove_tale(password);
            }
        }
    }
    else
    {
        printf("Error: Usage is: %s <input_path> <output_path> <password>\n", argv[0]);
        print_exit();
        return EXIT_FAILURE;
    }

    if (!processe(input_path, output_path, password))
    {
        print_exit();
        return EXIT_FAILURE;
    }

    print_exit();
    return EXIT_SUCCESS;
}

void print_exit(void)
{
    printf("\n=================================\n");
    printf("|               EXIT            |\n");
    printf("=================================\n");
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
bool processe(char *input, char *output, char *key)
{
    if (strcmp(input, output) == 0)
    {
        printf("Error: Input and output paths cannot be the same!\n");
        return false;
    }

    size_t keylen = strlen(key);
    if (keylen == 0)
    {
        printf("Error: Password cannot be empty!\n");
        return false;
    }

    FILE *input_file = fopen(input, "rb");
    if (input_file == NULL)
    {
        printf("Error: Input file did not open correctly!\n");
        return false;
    }

    FILE *output_file = fopen(output, "wb");
    if (output_file == NULL)
    {
        printf("Error: Output file did not open correctly!\n");
        fclose(input_file);
        return false;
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

    printf("Successfully encoded %s to %s\n", input, output);

    fclose(input_file);
    fclose(output_file);
    return true;
}