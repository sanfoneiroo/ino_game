// Ino-Game (Para Arduino e Shield Display LCD e 5 botões)

#include <LiquidCrystal.h>

// LCD Shield
LiquidCrystal lcd(8, 9, 4, 5, 6, 7);
#define BUTTONS_PIN A0

// Ler botão do shield
int lerBotao() {
  int leitura = analogRead(BUTTONS_PIN);
  if (leitura > 1000) return -1; // nenhum
  if (leitura < 100) return 0;   // Direita
  if (leitura < 200) return 1;   // Cima
  if (leitura < 400) return 2;   // Baixo
  if (leitura < 600) return 3;   // Esquerda
  if (leitura < 800) return 4;   // Select
  return -1;
}

// ===== Variáveis do jogo =====
const int SCREEN_WIDTH = 16;
const int GAME_START_COL = 3; // coluna do personagem
int player_y = 1; // linha inicial (0=cima,1=baixo)
bool paused = false;
int score = 0;
int game_speed = 300; // ms por frame
const int MIN_DISTANCE = 3; // colunas mínimas entre obstáculos

// Obstáculos: -1 = vazio, 0 = cima, 1 = baixo
int obstacles[SCREEN_WIDTH];
int last_obstacle_col = SCREEN_WIDTH - 1; // posição do último obstáculo gerado

void setup() {
  lcd.begin(16, 2);
  lcd.clear();
  lcd.print("Ino_Game");
  delay(2000);
  lcd.clear();

  // inicializa obstáculos vazios
  for (int i = 0; i < SCREEN_WIDTH; i++) obstacles[i] = -1;
  randomSeed(analogRead(A0));
}

void loop() {
  int botao = lerBotao();

  // Pausa / despausa
  if (botao == 4) paused = !paused;

  if (!paused) {
    // Movimento do personagem
    if (botao == 1) player_y = 0; // cima
    if (botao == 2) player_y = 1; // baixo

    // Move obstáculos da direita para esquerda
    for (int i = GAME_START_COL; i < SCREEN_WIDTH-1; i++) {
      obstacles[i] = obstacles[i+1];
    }
    obstacles[SCREEN_WIDTH-1] = -1; // coluna nova inicialmente vazia

    // Atualiza posição do último obstáculo
    if (last_obstacle_col > 0) last_obstacle_col--;

    // Distância desde último obstáculo
    int distance_from_last = SCREEN_WIDTH - 1 - last_obstacle_col;

    // Gera novo obstáculo se distância mínima atingida
    if (distance_from_last >= MIN_DISTANCE) {
      if (random(0, 4) == 0) { // 25% chance
        obstacles[SCREEN_WIDTH-1] = random(0, 2); // linha 0 ou 1
        last_obstacle_col = SCREEN_WIDTH - 1; // atualiza último obstáculo
      }
    }

    // Verifica colisão ou pontuação
    if (obstacles[GAME_START_COL] != -1) {
      if (obstacles[GAME_START_COL] == player_y) {
        gameOver();
      } else {
        score++; // passou corretamente
      }
    }

    drawScreen();
  } else {
    lcd.setCursor(0,0);
    lcd.print("PAUSED        ");
    lcd.setCursor(0,1);
    lcd.print("Score:");
    if (score < 10) lcd.print("0");
    lcd.print(score);
  }

  delay(game_speed);
}

// ===== Função de desenho =====
void drawScreen() {
  lcd.clear();

  // Linha 0
  lcd.setCursor(0,0);
  if (score < 10) lcd.print("0"); else lcd.print(score/10);
  lcd.print(score%10);
  lcd.print(" ");

  for (int col = GAME_START_COL; col < SCREEN_WIDTH; col++) {
    if (col == GAME_START_COL && player_y == 0) lcd.print("O"); // personagem cima
    else if (obstacles[col] == 0) lcd.print("I"); // obstáculo cima
    else lcd.print(" ");
  }

  // Linha 1
  lcd.setCursor(0,1);
  lcd.print("   "); // espaço pontuação
  for (int col = GAME_START_COL; col < SCREEN_WIDTH; col++) {
    if (col == GAME_START_COL && player_y == 1) lcd.print("O"); // personagem baixo
    else if (obstacles[col] == 1) lcd.print("I"); // obstáculo baixo
    else lcd.print(" ");
  }
}

// ===== Game Over =====
void gameOver() {
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("GAME OVER!");
  lcd.setCursor(0,1);
  lcd.print("Score:");
  if (score < 10) lcd.print("0");
  lcd.print(score);
  while(1); // trava o jogo
}
