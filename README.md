# 🦉 Jogo de Sobrevivência (C++ + Raylib)

Um jogo 2D desenvolvido em **C++** com a biblioteca [**Raylib**](https://www.raylib.com/), onde o objetivo é controlar um personagem animado com *sprite sheet*, desviar ou destruir os inimigos que caem do topo da tela e sobreviver pelo maior tempo possível para bater o próprio recorde.

---

## 🎮 Controles

| Ação | Tecla |
| :--- | :--- |
| **Mover para a esquerda** | `A` |
| **Mover para a direita** | `D` |
| **Pular** | `ESPAÇO` |
| **Atirar projétil** | `W` |
| **Rotacionar o personagem** | `R` (segurar) |
| **Iniciar / Reiniciar partida** | `ENTER` |
| **Fechar o jogo** | `ESC` ou botão `X` da janela |

---

## ✨ Funcionalidades

- **Animação por *Sprite Sheet***: Carrega a imagem `Owlet_Monster_Walk_6.png` com 6 quadros de animação, atualizados com base no tempo decorrido (`tempoPorFrame = 0.15s`) e espelhados automaticamente conforme a direção (`A`/`D`).
- **Pulo e Gravidade**: O personagem conta com física vertical simples (`gravidade = 1300.0f` e `forcaPulo = -550.0f`), impedindo pulos duplos no ar por meio da flag `noChao`.
- **Sistema de Projéteis**: Permite disparar até **10 projéteis simultâneos** (`maximoProjeteis = 10`) pressionando `W`. Ao acertar um inimigo, tanto o projétil quanto o inimigo são resetados/desativados.
- **Sistema de Áudio**: Trilha sonora em loop (`music.mp3`) com volume ajustado (`0.4f`) e efeitos sonoros para iniciar partida (`click.wav`), disparar (`laserShoot.wav`) e colidir com o inimigo (`hithurt.wav`).
- **Gerenciamento de Estados (`EstadoJogo`)**:
  - `INICIO`: Aguarda `ENTER` para iniciar a partida.
  - `JOGANDO`: Executa movimentação, pulo, tiros, animação, queda aleatória dos inimigos, áudio, colisão e contagem de tempo.
  - `FIM`: Exibe o tempo sobrevivido, o **recorde** da sessão e permite reiniciar com `ENTER`.
- **Hitbox Ajustada**: A caixa de colisão do jogador é reduzida para **60%** (`fatorHitbox = 0.6f`) do tamanho desenhado do sprite, tornando o desvio mais justo e preciso.
- **Inimigos Dinâmicos**: 5 inimigos circulares caem com posições horizontais e velocidades aleatórias (entre `350` e `420` px/s) e reaparecem no topo ao sair da tela ou serem atingidos.
- **Física com *Delta Time***: Uso de `GetFrameTime()` limitado a `0.05s` para manter a velocidade consistente independente da taxa de quadros.

---

## 📂 Arquivos Necessários (Assets)

Certifique-se de que a imagem e os áudios estejam na **mesma pasta** do executável:

- `Owlet_Monster_Walk_6.png` *(sprite sheet horizontal com 6 frames)*
- `music.mp3` *(música de fundo)*
- `hithurt.wav` *(efeito sonoro de colisão / game over)*
- `click.wav` *(efeito sonoro ao pressionar ENTER)*
- `laserShoot.wav` *(efeito sonoro de disparo)*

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

- **`struct Jogador`**: Centraliza posição (`x`, `y`), velocidades (`velocidadeX`, `velocidadeY`), `rotacao`, `direcao`, `frameAtual` e `tempoAcumulado`.
- **`struct Inimigo`**: Guarda posição (`x`, `y`), velocidade vertical (`velocidadeY`) e `raio`.
- **`struct Projetil`**: Controla posição (`x`, `y`), `velocidadeY`, `raio` e estado (`ativo`).
- **`enum EstadoJogo`**: Controla o fluxo entre `INICIO`, `JOGANDO` e `FIM`.
- **`resetarInimigo` / `resetarPartida`**: Funções auxiliares responsáveis por reposicionar inimigos com velocidade/posição aleatórias e reiniciar o estado completo da partida.
- **`DrawTexturePro`**: Desenha o quadro atual do *sprite sheet* com escala, espelhamento horizontal e rotação.
- **`CheckCollisionCircleRec` / `CheckCollisionCircles`**: Detectam a colisão entre inimigos e a `hitboxJogador`, e entre projéteis e inimigos.
- **Dispositivo de Áudio (`InitAudioDevice` / `CloseAudioDevice`)**: Gerencia carregamento, execução e liberação de memória dos sons e da música de fundo.