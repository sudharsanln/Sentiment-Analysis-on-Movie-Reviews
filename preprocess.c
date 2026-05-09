#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>
#include <stdlib.h>

// Removes HTML tags from a source string and saves it to a destination string
void remove_html_tags(const char *source, char *dest) {
    bool in_tag = false;
    int j = 0;
    
    for (int i = 0; source[i] != '\0'; i++) {
        if (source[i] == '<') {
            in_tag = true;
        } else if (source[i] == '>') {
            in_tag = false;
        } else if (!in_tag) {
            dest[j++] = source[i];
        }
    }
    dest[j] = '\0';
}

// Converts all alphabetical characters in a string to lowercase in-place
void lowercase_string(char *str) {
    for (int i = 0; str[i] != '\0'; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}

// Splits a string, removes punctuation, and stitches it back together with single spaces
void clean_and_tokenize(char *str, char *dest) {
    const char *delimiters = " \t\n.,!?();:\"[]{}-_*/\\";
    char *token = strtok(str, delimiters);
    
    dest[0] = '\0'; // Initialize empty string
    
    while (token != NULL) {
        strcat(dest, token);
        strcat(dest, " "); // Add space between words
        token = strtok(NULL, delimiters);
    }
    
    // Remove the trailing space at the end
    int len = strlen(dest);
    if (len > 0 && dest[len-1] == ' ') {
        dest[len-1] = '\0';
    }
}

// Converts string labels into numerical values (+1, 0, -1)
int encode_label(char *label) {
    // We lowercase the label first to handle "Positive", "positive", "POSITIVE"
    lowercase_string(label);
    
    if (strstr(label, "positive") != NULL) return 1;
    if (strstr(label, "neutral") != NULL) return 0;
    if (strstr(label, "negative") != NULL) return -1;
    
    return -99; // Error
}

int main() {
    // 1. Open the input dataset using the absolute Windows path (with double backslashes)
    FILE *infile = fopen("C:\\Users\\Farhan\\Downloads\\IMDB Dataset.csv\\IMDB Dataset.csv", "r");
    
    // This will save the output file directly into your current VS Code nlp folder
    FILE *outfile = fopen("cleaned_reviews.csv", "w");

    if (infile == NULL) {
        printf("Error: Could not open the IMDB dataset at the specified path.\n");
        printf("Please double-check that the file exists at C:\\Users\\Farhan\\Downloads\\IMDB Dataset.csv\\IMDB Dataset.csv\n");
        return 1;
    }
    if (outfile == NULL) {
        printf("Error: Could not create output file.\n");
        fclose(infile);
        return 1;
    }

    // Write the header for the new cleaned CSV
    fprintf(outfile, "cleaned_review,encoded_label\n");

    // Buffer to hold each line (8192 bytes to handle very long reviews)
    char line[8192];
    char cleaned_html[8192];
    char final_text[8192];

    int row_count = 0;

    // Skip the first line (CSV Header)
    fgets(line, sizeof(line), infile);

    printf("Processing IMDB dataset...\n");

    // 2. Read file line by line
    while (fgets(line, sizeof(line), infile)) {
        
        // Find the LAST comma in the line (separates review text from sentiment label)
        char *last_comma = strrchr(line, ',');
        
        if (last_comma != NULL) {
            // Split the string into two parts at the last comma
            *last_comma = '\0'; 
            char *review_text = line;
            char *label = last_comma + 1;

            // Remove newline characters from the label
            label[strcspn(label, "\r\n")] = 0;

            // --- RUN PREPROCESSING ---
            
            // A. Remove HTML (IMDB dataset has a LOT of <br /> tags)
            remove_html_tags(review_text, cleaned_html);
            
            // B. Lowercase
            lowercase_string(cleaned_html);
            
            // C. Tokenize/Remove Punctuation
            clean_and_tokenize(cleaned_html, final_text);
            
            // D. Encode Label
            int encoded = encode_label(label);

            // 3. Write the cleaned row to the new file
            // We wrap final_text in quotes so spaces don't break the new CSV format
            fprintf(outfile, "\"%s\",%d\n", final_text, encoded);
            
            row_count++;
            
            // Print progress every 5000 rows so you know it hasn't frozen
            if (row_count % 5000 == 0) {
                printf("Processed %d rows...\n", row_count);
            }
        }
    }

    printf("Success! Processed %d reviews.\n", row_count);
    printf("Check your VS Code folder for 'cleaned_reviews.csv'\n");

    // Close the files
    fclose(infile);
    fclose(outfile);

    return 0;
}