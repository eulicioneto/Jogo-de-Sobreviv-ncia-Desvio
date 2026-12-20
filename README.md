# 🦉 Jogo de Sobrevivência / Desvio (C++ + Raylib)

Um jogo 2D desenvolvido em **C++** com a biblioteca [**Raylib**](https://www.raylib.com/), onde o objetivo é controlar um personagem animado com *sprite sheet* e desviar de inimigos que caem do topo da tela pelo maior tempo possível para bater o próprio recorde.

---

## 🎮 Controles

| Ação | Tecla |
| :--- | :--- |
| **Mover para a esquerda** | `A` |
| **Mover para a direita** | `D` |
| **Rotacionar o personagem** | `R` (segurar) |
| **Iniciar / Reiniciar partida** | `ENTER` |
| **Fechar o jogo** | `ESC` ou botão `X` da janela |

---

## ✨ Funcionalidades

- **Animação por *Sprite Sheet***: Carrega a imagem `Owlet_Monster_Walk_6.png` com 6 quadros de animação, atualizados com base no tempo decorrido (`tempoPorFrame = 0.15s`) e espelhados automaticamente conforme a direção (`A`/`D`).
- **Gerenciamento de Estados (`EstadoJogo`)**:
  - `INICIO`: Aguarda `ENTER` para iniciar.
  - `JOGANDO`: Executa movimentação, animação, queda aleatória dos inimigos, colisão e contagem de tempo.
  - `FIM`: Exibe o tempo sobrevivido, o **recorde** da sessão e permite reiniciar com `ENTER`.
- **Hitbox Ajustada**: A caixa de colisão do jogador é reduzida para **60%** (`fatorHitbox = 0.6f`) do tamanho desenhado do sprite, tornando o desvio mais justo e preciso.
- **Inimigos Dinâmicos**: 5 inimigos circulares caem com posições horizontais e velocidades aleatórias (entre `300` e `370` px/s) e reaparecem no topo ao sair da tela.
- **Física com *Delta Time***: Uso de `GetFrameTime()` limitado a `0.05s` para manter a velocidade consistente.

---

## 📂 Arquivo Necessário

Certifique-se de que a imagem do personagem esteja na **mesma pasta** do executável:
- `Owlet_Monster_Walk_6.png` (sprite sheet horizontal com 6 frames)

---

## ⚙️ Pré-requisitos

- Compilador C++ (`g++` ou `clang++`) com suporte a C++11 ou superior.
- Biblioteca **Raylib** instalada no sistema.

---

## 🚀 Como Compilar e Executar

> **Nota:** Substitua `main.cpp` abaixo pelo nome real do seu arquivo `.cpp`, se for diferente.

### 🐧 Linux (Ubuntu / Debian)
```bash
g++ main.cpp -o jogo -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
./jogo
```

### 🪟 Windows (MinGW / MSYS2 / w64devkit)
```bash
g++ main.cpp -o jogo.exe -lraylib -lopengl32 -lgdi32 -lwinmm
./jogo.exe
```

### 🍎 macOS (Homebrew)
```bash
g++ main.cpp -o jogo -lraylib -framework OpenGL -framework Cocoa -framework IOKit -framework CoreVideo
./jogo
```

---

## 🛠️ Estrutura Básica do Código

- **`struct Inimigo`**: Guarda posição (`x`, `y`), velocidade vertical (`velocidadeY`) e `raio`.
- **`enum EstadoJogo`**: Controla o fluxo entre `INICIO`, `JOGANDO` e `FIM`.
- **`DrawTexturePro`**: Responsável por desenhar o quadro atual do *sprite sheet* com escala, espelhamento horizontal e rotação.
- **`CheckCollisionCircleRec`**: Detecta a colisão entre os inimigos circulares e a `hitboxJogador`.