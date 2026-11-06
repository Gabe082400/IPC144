/*
  IPC144 Lab5
  Secret Message Machine
  File: lab5.h
*/
#ifndef LAB5_H
#define LAB5_H

#include <stdio.h>

/// @brief Count alphabetic characters (a-z, A-Z) in the string
/// @param message null-terminated input string
/// @return count of letters
int countAlpha(const char message[]);

/// @brief Return total number of characters (length) before null terminator
/// @param message null-terminated input string
/// @return string length
int numChars(const char message[]);

/// @brief Reverse the characters inside the string in-place
/// @param message null-terminated string to reverse
void reverse(char message[]);

/// @brief Encode one character: add key, wrap around for letters/digits
/// @param ch original char
/// @param key shift value
/// @return encoded character
char encode(char ch, int key);

/// @brief Decode one character: subtract key, wrap around for letters/digits
/// @param ch encoded char
/// @param key shift value
/// @return decoded character
char decode(char ch, int key);

/// @brief Scramble (encode): apply encode() with key array, then reverse string
/// @param message string to encode
/// @param key the key number array
/// @param start starting index in key array
void scramble(char message[], const int key[], int start);

/// @brief Unscramble (decode): reverse string first, then apply decode()
/// @param message string to decode
/// @param key the key number array
/// @param start starting index in key array
void unscramble(char message[], const int key[], int start);

/// @brief Helper function provided by lab: read message safely
/// @param message char buffer
/// @param max max characters to read
void readMessage(char message[], int max);

/// @brief Print program banner and menu
void printMenu(void);

#endif

