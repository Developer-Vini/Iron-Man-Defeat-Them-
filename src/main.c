#include "raylib.h"
#include "raymath.h"

typedef struct {
    Model modelo;
    Vector3 posicao;
    float rotacao;
    float escala;
} Jogador;
typedef struct {
    float ombro;
    float altura;
    float distancia;
} ConfigCamera;


void ajustarCamera(ConfigCamera *config){
    float passo = 1.0f * GetFrameTime();

    if(IsKeyDown(KEY_RIGHT)) config->ombro += passo;
    if(IsKeyDown(KEY_LEFT)) config->ombro -= passo;
    if(IsKeyDown(KEY_UP)) config->distancia -= passo;
    if(IsKeyDown(KEY_DOWN)) config->distancia += passo;
    if(IsKeyDown(KEY_W)) config->altura += passo;
    if(IsKeyDown(KEY_S)) config->altura -= passo;
}

void atualizarCamera(Camera3D *camera, const ConfigCamera *config, Vector3 alvo){
    float x = alvo.x - config->ombro;

    camera->target = (Vector3){x, alvo.y + config->altura, alvo.z - config->distancia};
    camera->position = (Vector3){x, alvo.y + config->altura - 0.2f, alvo.z + 3.0f};
}
Jogador carregarJogador(const char *caminho){
    Jogador jogador = { 0 };

    TraceLog(LOG_INFO, "pasta: %s", GetWorkingDirectory());
    TraceLog(LOG_INFO, "existe? %s", FileExists(caminho) ? "sim" : "nao");

    jogador.rotacao = 90.0f;
    
    jogador.modelo = LoadModel(caminho);
    BoundingBox caixa = GetModelBoundingBox(jogador.modelo);
    float altur = caixa.max.y - caixa.min.y;
    
    Vector3 centro = {
        (caixa.min.x + caixa.max.x) * 0.5f * jogador.escala, caixa.min.y * jogador.escala,(caixa.min.z + caixa.max.z) * 0.5f * jogador.escala
    };


    centro = Vector3RotateByAxisAngle(centro, (Vector3){0.0f, 1.0f, 0.0f}, jogador.rotacao * DEG2RAD);

    jogador.escala =  (altur > 0.0f) ? 1.8 / altur : 1.0f;
    jogador.posicao = Vector3Negate(centro);
    return jogador;
}

void desenharJogador(const Jogador *jogador){
    Vector3 eixoY = { 0.0f, 1.0f, 0.0f};
    Vector3 escala = { jogador->escala, jogador->escala, jogador->escala};

    DrawModelEx(jogador->modelo, jogador->posicao, eixoY, jogador->rotacao, escala, WHITE);
}

void desenharChao(void){
    DrawPlane((Vector3){0.0f, -0.01f, 0.0f}, (Vector2){50.0f, 50.0f}, LIGHTGRAY);    
    DrawGrid(50, 1.0f);
}
void iniciarJanela(void){
    InitWindow(800, 600, "Iron Man: Defeat Them");
    SetTargetFPS(60);
}
void desenharJogo(Camera3D camera, const Jogador *jogador){
    ClearBackground(RAYWHITE);
    BeginDrawing();
        BeginMode3D(camera);
            desenharChao();
            desenharJogador(jogador);            
        EndMode3D();
        DrawFPS(10, 10);
    EndDrawing();
}
void unload(Jogador *jogador){
    UnloadModel(jogador->modelo);
}
Camera3D criarCamera(Vector3 alvo){
    const float ombro = 0.6f;
    const float altura= 1.6;
    const float distancia = 2.2f;

    float x = alvo.x - ombro;

    Camera3D camera = { 0 };
    camera.target = (Vector3){x, alvo.y + 1.4f, alvo.z + 3.0f};
    camera.position = (Vector3){x, alvo.y + altura, alvo.z - distancia};
    camera.fovy = 65.0f;
    camera.up = (Vector3){0.0f, 1.0f, 0.0f};
    camera.projection = CAMERA_PERSPECTIVE;
    return camera;
}
int main(){

    iniciarJanela();

    Jogador jogador = carregarJogador("assets/3DModels/iron.glb");
    Camera3D camera = criarCamera((Vector3){0.0f, 0.0f, 0.0f});
    ConfigCamera config = { 0.12f, 2.05f, 22.98f};

    while (!WindowShouldClose()){
        ajustarCamera(&config);
        atualizarCamera(&camera, &config, (Vector3){0.0f, 0.0f, 0.0f});

        // if(IsKeyPressed(KEY_R)){
        //     jogador.rotacao += 90.0f;
        // }
        if(IsKeyPressed(KEY_ENTER)){
            TraceLog(LOG_INFO, "ombro %.2f altura %.2f distancia %.2f", config.ombro, config.altura, config.distancia);
        }

        desenharJogo(camera, &jogador);
    }
    
    unload(&jogador);


    CloseWindow();
    return 0;
}