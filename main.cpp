    #include "raylib.h"

    struct Inimigo{

        float x;
        float y;
        float velocidadeY;
        float raio;

    };

    enum EstadoJogo{
      
        INICIO,
        JOGANDO,
        FIM

    };

    struct Projetil{

        float x;
        float y;
        float velocidadeY;
        float raio;
        bool ativo;

    };

    struct Jogador{

        float x;
        float y;
        float velocidadeX;
        float velocidadeY;
        float rotacao;
        int direcao;
        int frameAtual; 
        float tempoAcumulado;

    };

    void resetarInimigo(Inimigo &inimigo, int larguraTela){

        inimigo.y = -inimigo.raio;
        inimigo.x = (float)GetRandomValue((int)inimigo.raio, larguraTela - (int)inimigo.raio);
        inimigo.velocidadeY = (float)GetRandomValue(350, 420);

    }

    void resetarPartida(Jogador &jogador, float &tempoSobrevivendo, Inimigo inimigo[], int totInimigos, int larguraTela, Projetil projeteis[], int qtdProjeteis, bool &noChao){

        jogador = {400.0f, 450.0f, 300.0f, 0.0f, 0.0f, 1, 0, 0.0f};
        tempoSobrevivendo = 0.0f;
        
        for(int i = 0; i < totInimigos; i++){

            resetarInimigo(inimigo[i], larguraTela);
            inimigo[i].y = -(i * 100);

        }

        for(int i = 0; i < qtdProjeteis; i++){

            projeteis[i].ativo = false;

        }

        noChao = true;

    }

    int main(){

        const int larguraTela = 900;
        const int alturaTela = 500;

        InitWindow(larguraTela, alturaTela, "Jogo");
        SetTargetFPS(60);

        Texture2D sheet = LoadTexture("Owlet_Monster_Walk_6.png");

        InitAudioDevice();
        Sound somBatida = LoadSound("hithurt.wav");
        Music musicaFundo = LoadMusicStream("music.mp3");
        Sound somEnter = LoadSound("click.wav");
        Sound somTiro = LoadSound("laserShoot.wav");

        PlayMusicStream(musicaFundo);
        SetMusicVolume(musicaFundo, 0.4f);

        float escala = 2.0f; 

        Jogador jogador = {400.0f, 450.0f, 300.0f, 0.0f, 0.0f, 1, 0, 0.0f};

        const int maximoProjeteis = 10;

        Projetil projetil[maximoProjeteis];

        for(int i = 0; i < maximoProjeteis; i++){

            projetil[i].raio = 6.0f;
            projetil[i].velocidadeY = -600.0f;
            projetil[i].ativo = false;

        }

        int totalFrames = 6;
        float larguraQuadro = (float)sheet.width / totalFrames; //Largura de cada quadro
        float alturaQuadro = (float)sheet.height; //Altura do Quadro

        Rectangle source = {0, 0, larguraQuadro, alturaQuadro};

        Rectangle dest = {0, 0, larguraQuadro * escala, alturaQuadro * escala};

        Vector2 origin = {dest.width / 2.0f, dest.height / 2.0f};

        float tempoPorFrame = 0.15f;

        const int totInimigos = 5;

        float recorde = 0.0f;

        const float gravidade = 1300.0f;
        const float chaoY = 450.0f;
        const float forcaPulo = -550;

        bool noChao = true;

        Inimigo inimigo[totInimigos];

        for(int i = 0; i < totInimigos; i++){

        inimigo[i].raio = 20.0f;
        resetarInimigo(inimigo[i], larguraTela);
        inimigo[i].y = - (i * 100);

        }

        float tempoSobrevivendo = 0.0f;

        EstadoJogo estado = INICIO;

        while(!WindowShouldClose()){

            float dt = GetFrameTime();

            if(dt > 0.05f) dt = 0.05f;

            if(estado == INICIO || estado == FIM){

                if(IsKeyPressed(KEY_ENTER)){
                    PlaySound(somEnter);
                    estado = JOGANDO;
                   
                    resetarPartida(jogador, tempoSobrevivendo, inimigo, totInimigos, larguraTela, projetil, maximoProjeteis, noChao);

                }

            }

            if(estado == JOGANDO){

                UpdateMusicStream(musicaFundo);

                tempoSobrevivendo += dt;

                jogador.tempoAcumulado += dt;

                if(jogador.tempoAcumulado >= tempoPorFrame){
                    jogador.tempoAcumulado = 0.0f;
                    jogador.frameAtual++;
                    if(jogador.frameAtual >= totalFrames) jogador.frameAtual = 0;
                    source.x = larguraQuadro * jogador.frameAtual;
                }

                if(IsKeyPressed(KEY_SPACE) && noChao){

                    jogador.velocidadeY = forcaPulo;
                    noChao = false;

                }

                jogador.velocidadeY += gravidade * dt;

                jogador.y += jogador.velocidadeY * dt;

                if(jogador.y > chaoY){

                    jogador.y = chaoY;
                    jogador.velocidadeY = 0.0f;
                    noChao = true;

                }

                if(IsKeyPressed(KEY_W)){
                    PlaySound(somTiro);
                    for(int i = 0; i < maximoProjeteis; i++){

                        if(!projetil[i].ativo){

                            projetil[i].x = jogador.x;
                            projetil[i].y = jogador.y - 20.0f;
                            projetil[i].ativo = true;
                            break;

                        }

                    }

                }

                for(int i = 0; i < maximoProjeteis; i++){

                    if(projetil[i].ativo){

                        projetil[i].y +=projetil[i].velocidadeY * dt;

                    for(int j = 0; j < totInimigos; j++){

                        if(CheckCollisionCircles({projetil[i].x, projetil[i].y}, projetil[i].raio, {inimigo[j].x, inimigo[j].y}, inimigo[j].raio)){
                            projetil[i].ativo = false;
                            resetarInimigo(inimigo[j], larguraTela);
                            break;
                        }

                    }
                        if(projetil[i].y + projetil[i].raio < 0){
                            projetil[i].ativo = false;
                        }

                    }

                }

                if(IsKeyDown(KEY_D)){jogador.direcao = 1; jogador.x += jogador.velocidadeX * dt;}
                if(IsKeyDown(KEY_A)){jogador.direcao = -1; jogador.x -= jogador.velocidadeX * dt;}
                if(IsKeyDown(KEY_R)) jogador.rotacao += 180.0f * dt;

                float meiaLargura = dest.width / 2.0f;
                float meiaAltura = dest.height / 2.0f;

                if(jogador.x + meiaLargura > larguraTela) jogador.x = larguraTela - meiaLargura;
                if(jogador.x - meiaLargura < 0) jogador.x = meiaLargura;
                if(jogador.y + meiaAltura > alturaTela) jogador.y = alturaTela - meiaAltura;
                if(jogador.y - meiaAltura < 0) jogador.y = meiaAltura;

                dest.x = jogador.x;
                dest.y = jogador.y;
                source.width = larguraQuadro * jogador.direcao;

                float fatorHitbox = 0.6f;

                float larguraHitbox = dest.width * fatorHitbox;
                float alturaHitbox  = dest.height * fatorHitbox;

                Rectangle hitboxJogador = {
                jogador.x - (larguraHitbox / 2.0f),
                jogador.y - (alturaHitbox / 2.0f),
                larguraHitbox,
                alturaHitbox
                };

                for(int i = 0; i < totInimigos; i++){

                    inimigo[i].y += inimigo[i].velocidadeY * dt;

                    if(inimigo[i].y - inimigo[i].raio > alturaTela){

                        resetarInimigo(inimigo[i], larguraTela);

                    }

                    if(CheckCollisionCircleRec({inimigo[i].x, inimigo[i].y}, inimigo[i].raio, hitboxJogador)){

                        PlaySound(somBatida);

                        estado = FIM;

                        if(tempoSobrevivendo > recorde){
                            recorde = tempoSobrevivendo;
                        }

                    }

                }

            }

            BeginDrawing();
                ClearBackground(RAYWHITE);

                if(estado == FIM){
                    DrawText(TextFormat("Tempo: %.1f s", tempoSobrevivendo), 20, 20, 40, BLACK);
                    DrawText(TextFormat("Recorde: %.1f s", recorde), 20, 70, 40, BLACK);
                    DrawText("Clique em ENTER para jogar novamente", 60, 225, 40, BLACK);
                }else if(estado == JOGANDO){

                    for(int i = 0; i < maximoProjeteis; i++){

                        if(projetil[i].ativo){
                            DrawCircle((int)projetil[i].x, (int)projetil[i].y, projetil[i].raio, BLUE);
                        }

                    }

                    DrawTexturePro(sheet, source, dest, origin, jogador.rotacao, WHITE);
                    for(int i = 0; i < totInimigos; i++){
                        DrawCircle((int)inimigo[i].x, (int)inimigo[i].y, inimigo[i].raio, RED);
                    }

                    DrawText(TextFormat("Tempo: %.1f s", tempoSobrevivendo), 20, 20, 40, BLACK);

                }else{

                    DrawText("Clique em ENTER para iniciar", 120, 225, 40, BLACK);

                }
            EndDrawing();

        }

        UnloadTexture(sheet);
        UnloadSound(somBatida);
        UnloadSound(somEnter);
        UnloadSound(somTiro);
        UnloadMusicStream(musicaFundo);
        CloseAudioDevice();

        CloseWindow();
        return 0;

    
    }
