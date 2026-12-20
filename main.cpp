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

    int main(){

        const int larguraTela = 900;
        const int alturaTela = 500;

        InitWindow(larguraTela, alturaTela, "Jogo");
        SetTargetFPS(60);

        Texture2D sheet = LoadTexture("Owlet_Monster_Walk_6.png");

        float posX = 400.0f;
        float posY = 450.0f;
        float velocidadeX = 300.0f;
        //float velocidadeY = 200.0f;
        float escala = 2.0f; 
        //float larguraDesenhada = sheet.width * escala;
        //float alturaDesenhada = sheet.height * escala;

        int totalFrames = 6;
        int frameAtual = 0; //Frame
        float larguraQuadro = (float)sheet.width / totalFrames; //Largura de cada quadro
        float alturaQuadro = (float)sheet.height; //Altura do Quadro

        Rectangle source = {0, 0, larguraQuadro, alturaQuadro};

        Rectangle dest = {0, 0, larguraQuadro * escala, alturaQuadro * escala};

        Vector2 origin = {dest.width / 2.0f, dest.height / 2.0f};

        float rotacao = 0.0f;

        int direcao = 1;

        float tempoAcumulado = 0.0f;
        float tempoPorFrame = 0.15f;

        const int totInimigos = 5;

        float recorde = 0.0f;

        Inimigo inimigo[totInimigos];

        for(int i = 0; i < totInimigos; i++){

        inimigo[i].raio = 20.0f;
        inimigo[i].y = -inimigo[i].raio - (i * 100);
        inimigo[i].x = (float)GetRandomValue((int)inimigo[i].raio, (int)larguraTela - inimigo[i].raio);
        inimigo[i].velocidadeY = (float)GetRandomValue(300,370);

        }

        float tempoSobrevivendo = 0.0f;

        EstadoJogo estado = INICIO;

        while(!WindowShouldClose()){

            float dt = GetFrameTime();

            if(dt > 0.05f) dt = 0.05f;

            /*if(tempoAcumulado >= tempoPorFrame){

                tempoAcumulado = 0.0f;
                frameAtual++;
                if(frameAtual >= totalFrames){
                    frameAtual = 0;
                }

                source.x =  frameAtual * larguraQuadro;

            }*/

            if(estado == INICIO || estado == FIM){

                if(IsKeyPressed(KEY_ENTER)){

                    estado = JOGANDO;
                    tempoSobrevivendo = 0.0f;
                    posX = 400.0f;

                    for(int i = 0; i < totInimigos; i++){

                        inimigo[i].y = -inimigo[i].raio - (i * 100);
                        inimigo[i].x = (float)GetRandomValue((int)inimigo[i].raio, larguraTela - (int)inimigo[i].raio);
                        inimigo[i].velocidadeY = (float)GetRandomValue(300, 370);

                    }

                }

            }

            if(estado == JOGANDO){

                tempoSobrevivendo += dt;

                tempoAcumulado += dt;

                if(tempoAcumulado >= tempoPorFrame){
                    tempoAcumulado = 0.0f;
                    frameAtual++;
                    if(frameAtual >= totalFrames) frameAtual = 0;
                    source.x = larguraQuadro * frameAtual;
                }

                if(IsKeyDown(KEY_D)){direcao = 1; posX += velocidadeX * dt;}
                if(IsKeyDown(KEY_A)){direcao = -1; posX -= velocidadeX * dt;}
                if(IsKeyDown(KEY_R)) rotacao += 180.0f * dt;

                float meiaLargura = dest.width / 2.0f;
                float meiaAltura = dest.height / 2.0f;

                if(posX + meiaLargura > larguraTela) posX = larguraTela - meiaLargura;
                if(posX - meiaLargura < 0) posX = meiaLargura;
                if(posY + meiaAltura > alturaTela) posY = alturaTela - meiaAltura;
                if(posY - meiaAltura < 0) posY = meiaAltura;

                dest.x = posX;
                dest.y = posY;
                source.width = larguraQuadro * direcao;

                float fatorHitbox = 0.6f;

                float larguraHitbox = dest.width * fatorHitbox;
                float alturaHitbox  = dest.height * fatorHitbox;

                Rectangle hitboxJogador = {
                posX - (larguraHitbox / 2.0f),
                posY - (alturaHitbox / 2.0f),
                larguraHitbox,
                alturaHitbox
                };

                for(int i = 0; i < totInimigos; i++){

                    inimigo[i].y += inimigo[i].velocidadeY * dt;

                    if(inimigo[i].y - inimigo[i].raio > alturaTela){

                        inimigo[i].y = -inimigo[i].raio;
                        inimigo[i].x = (float)GetRandomValue((int)inimigo[i].raio, larguraTela - (int)inimigo[i].raio);
                        inimigo[i].velocidadeY = (float)GetRandomValue(300, 370);

                    }

                    if(CheckCollisionCircleRec({inimigo[i].x, inimigo[i].y}, inimigo[i].raio, hitboxJogador)){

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

                    DrawTexturePro(sheet, source, dest, origin, rotacao, WHITE);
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

        CloseWindow();
        return 0;

    
    }
