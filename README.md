# CHIP-8 Emulator

Um interpretador CHIP-8 desenvolvido em C++, como projeto de aprendizado sobre arquitetura de computadores, organização de memória e desenvolvimento de emuladores.

## Sobre o CHIP-8

CHIP-8 é uma linguagem interpretada criada na década de 1970 para computadores como o COSMAC VIP.

Sua arquitetura possui:

- 4 KB de memória;
- 16 registradores de propósito geral (V0–VF);
- Program Counter (PC);
- Registrador de índice (I);
- Pilha de 16 posições;
- Display monocromático de 64 × 32 pixels;
- Temporizadores de atraso e som, atualizados a 60 Hz;
- Teclado hexadecimal de 16 teclas.

## Tecnologias

- C++
- CMake

## Estado do desenvolvimento

O projeto está em desenvolvimento.

### Implementado / em desenvolvimento

- [x] Estrutura inicial da classe `Chip8`;
- [x] Definição de tipos inteiros (`Byte`, `Word`, etc.);
- [x] Alocação de 4096 bytes de memória;
- [x] Estrutura lógica do display (64 × 32);
- [x] Estrutura da pilha (16 posições);
- [x] Carregamento do fontset hexadecimal na memória;
- [x] Inicialização do PC em `0x200`;
- [x] Implementação inicial do Fetch de instruções de 16 bits;
- [ ] Finalização e validação das operações da pilha;
- [ ] Ciclo Fetch–Decode–Execute;
- [ ] Implementação dos opcodes;
- [ ] Temporizadores;
- [ ] Entrada do teclado;
- [ ] Renderização gráfica;
- [ ] Carregamento de ROMs;
- [ ] Testes de compatibilidade.

## Compilação

O projeto utiliza CMake.

```bash
cmake -S . -B build
cmake --build build
```

## Referências e créditos

Este projeto utiliza como referências os seguintes materiais:

- [Guide to making a CHIP-8 emulator — Tobias V. I. Langhoff](https://tobiasvl.github.io/blog/write-a-chip-8-emulator/)

- [Cowgod's CHIP-8 Technical Reference](https://tiopez.com/simulation/chip8/docs/cowgod_chip8_ref.pdf)

Os materiais acima são utilizados como documentação e referência técnica durante o desenvolvimento.

---

**Status:** Work in Progress.
