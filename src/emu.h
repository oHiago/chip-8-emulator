#pragma once

#include "types.h"

class Chip8 {
public:
    Chip8();
    void CicloBusca();

private:
    Byte memory[4096] = {0};
    Byte display[64][32];
    Word pilha[16];
    Byte SP = 0;
    Word PC = 0x200;
    Byte V[16] = {0};

    void clearDisplay();
    void push(Word address);
    Word pop();
};