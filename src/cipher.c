#include "cipher.h"
#include <ctype.h>

void j_encrypt(char* text, int key){
    int first_digit = key / 100; 
    int shift_value = key % 100;
    int final_shift = (first_digit % 2 == 0) ? (shift_value % 26) : -(shift_value % 26);

    int i = 0;
    int j = 0;

    
    while (text[i] != '\0') {
        // Ako karakter nije razmak, procesiraj ga i "pomjeri" naprijed u nizu
        if (text[i] != ' ') {

            char c = text[i];

            if (isalpha(c)) {

                char base = isupper(c) ? 'A' : 'a';
                int next = (c - base + final_shift) % 26;
                if (next < 0) next += 26;
                c = (char)(next + base);
            } 
            c ^= (key & 0xFF);
            text[j] = c;
            j++; 
        }
        i++; 
    }
    text[j] = '\0'; // VRLO BITNO: Postavi novi kraj stringa na novu poziciju
    
}

void j_decrypt(char* text , int key){
    int first_digit = key / 100;
    int shift_value = key % 100;

    int final_shift = (first_digit % 2 == 0)
                        ? -(shift_value % 26)
                        : (shift_value % 26);

    for (int i = 0; text[i] != '\0'; i++) {

        text[i] ^= (key & 0xFF);   // XOR se prvi skida

        if (isalpha(text[i])) {
            char base = isupper(text[i]) ? 'A' : 'a';
            int next = (text[i] - base + final_shift) % 26;
            if (next < 0) next += 26;
            text[i] = (char)(next + base);
        }
    }
}