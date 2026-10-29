#ifndef OS_KEYBOARD_H
#define OS_KEYBOARD_H

#include <stdint.h>

#include "../kernel/inputs/keyboard.h"

char keyboard_get_character(uint8_t scancode);

void keyboard_change_callback(KeyboardKeyCallback callback);

#endif // OS_KEYBOARD_H