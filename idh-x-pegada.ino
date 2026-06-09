#include <Keypad.h> //Incluímos a biblioteca necessária para a lógica do código

// --- Constantes Conguráveis ---
// Meta da pegada de carbono sustentável (em toneladas de CO2 por pessoa/ano)
// Baseado nas metas do Acordo de Paris para 2050.
#define LIMITE_PEGADA_SUSTENTAVEL 2.0 

/*Indicamos em qual pino do arduino cada LED está conectado, funciona como um apelido.*/
#define LED_VERDE A0
#define LED_AMARELO A1
#define LED_LARANJA A2
#define LED_VERMELHO A3

/*Especificamos o número de linhas e colunas do teclado em constantes, pois é um valor que não vai sofrer alteração durante o funcionamento do código.*/
const byte numRows = 4;
const byte numCols = 4;

//Indicamos qual é o conteúdo ( a tecla ) para cada par de linha e coluna.
char keymap[numRows][numCols] = 
{
  {'1', '2', '3', 'A'}, 
  {'4', '5', '6', 'B'}, 
  {'7', '8', '9', 'C'},
  {'*', '0', '#', 'D'}
};
/*Indica em quais pinos do Arduino as linhas do teclado estão conectadas, começando pela linha 1.*/
byte rowPins[numRows] = {9, 8, 7, 6};

/*Indica em quais pinos do Arduino as colunas do teclado estão conectadas, começando pela coluna 1.*/
byte colPins[numCols] = {5, 4, 3, 2};

/*Criamos um objeto teclado, que vai gerenciar as linhas e colunas internamente e retorna o valor lido pelo teclado.*/
Keypad teclado = Keypad(makeKeymap(keymap), rowPins, colPins, numRows, numCols);

// - - - - - - - - - - - - - - - - - Configuração inicial do circuito  - - - - - - - - - - - - - - - - - 
/*Definimos quais pinos vamos usar para os LEDs e que eles serão utilizados no modo saída, ou seja, um sinal digital será apenas enviado por meio deles.*/
void setup() {
  pinMode(LED_VERDE, OUTPUT);
  pinMode(LED_AMARELO, OUTPUT);
  pinMode(LED_LARANJA, OUTPUT);
  pinMode(LED_VERMELHO, OUTPUT);
  
  Serial.begin(9600); /*Define a velocidade de comunicação do arduino com o computador, esse é o valor padrão.*/
  Serial.println("\n\nSistema de Análise de Sustentabilidade Iniciado"); /* Texto que será impresso no terminal.*/
}

// - - - - - - - - - - - - - - - - - Programa principal  - - - - - - - - - - - - - - - - - 
void loop() {
//Aqui são definidas variáveis para guardar os valores lidos do teclado.
//o tipo float indica que são variáveis que possuem parte decimal.
  float idhValue;
  float pegadaValue;

  do {
    Serial.println("\nInsira o IDH (valor entre 0.0 e 1.0) e pressione '#'.\n\tUse o * (asterisco) como separador decimal."); // Mensagem que será impressa no terminal.

    idhValue = lerValorDoTeclado();// idhValue recebe o valor lido pelo teclado.
/*lerValorDoTeclado() é uma função, uma sequência de passos que é executada neste momento do código, segundo a sua definição que aparecerá posteriormente.
    
    if (idhValue < 0.0 || idhValue > 1.0) { /* Se a condição entre os parênteses de: if( <condição>) { <comando>} for verdadeira, o comando será executado, neste caso a mensagem será impressa no terminal.*/
      Serial.println("--> ERRO: Valor invalido! O IDH deve estar entre 0.0 e 1.0.");
    }

  } while (idhValue < 0.0 || idhValue > 1.0); /* Indica que condição deve ser verdadeira para os passos internos serem executados. Os comandos incluídos entre do{ (...) } while
(...) são repetidos até que condição seja falsa.*/
  
  Serial.print("IDH lido: ");
  Serial.println(idhValue, 3); // Imprime o valor de IDH lido.
  
  Serial.println("Agora, insira a Pegada de Carbono (em toneladas) e pressione '#'.\n\tUse o * (asterisco) como separador decimal.");
  pegadaValue = lerValorDoTeclado();  /* Guarda o valor da Pegada de Carbono enviada pelo  usuário.*/
  Serial.print("Pegada de Carbono lida: ");
  Serial.println(pegadaValue, 3);  // Imprime o valor da Pegada de Carbono lido.
  
  Serial.println("Valores recebidos. Processando...");

  processarValores(idhValue, pegadaValue); /*Chama a função “processarValores()” passando o conteúdo das variáveis idhValue e pegadaValue.*/

  Serial.println("------------------------------------");
  delay(1000);
}
//Definição da função chamada anteriormente
//Ela identifica qual tecla foi pressionada, pela da varredura das linhas e colunas.
float lerValorDoTeclado() {
  char buffer[10]; //Reserva 10 posições na memória
  byte index = 0;

  //Percorre todas as posições reservadas e coloca o valor zero nelas.
  for(int i = 0; i < 10; i++) { buffer[i] = 0; }  

  Serial.print("Valor: "); //Mensagem para ser exibida no terminal.

  while (true) {
    char key = teclado.getKey(); // Obtemos o valor da tecla pressionada.

    if (key) {  /*Se houve alguma chave pressionada, verificamos se é um caracter especial ou um valor.*/
      
      if (key == '#') {
        Serial.println();
        buffer[index] = '\0';
        return atof(buffer);
      }
      
      else if (key == 'C') {
        Serial.println("\nEntrada limpa. Digite novamente.");
        Serial.print("Valor: ");
        index = 0;
        for(int i = 0; i < 10; i++) { buffer[i] = 0; }
      }
      
      else {
        if (index < (sizeof(buffer) - 1)) {
          Serial.print(key);
          
          if (key == '*') {
            buffer[index] = '.';
          } else {
            buffer[index] = key;
          }
          index++;
        }
      }
    }
    delay(10);
  }
}

/*Função que sinaliza a pegada ecológica, que depende dos valores de idh e da pegada ecológica passados para ela.*/
void processarValores(float idh, float pegada) {

//Todos os LEDs são desligados
  digitalWrite(LED_VERDE, LOW);
  digitalWrite(LED_AMARELO, LOW);
  digitalWrite(LED_LARANJA, LOW);
  digitalWrite(LED_VERMELHO, LOW);

//É avaliada a pegada de carbono neste trecho.
/*A indicação é feita por meio da mensagem a ser escrita no terminal e pelo LED que recebe o nível lógico alto (HIGH).*/

  if (idh >= 0.8) { //Se o IDH for igual ou maior que 0.8
    if (pegada > LIMITE_PEGADA_SUSTENTAVEL) { /*Se a pegada está acima do limite sustentável.*/
      Serial.println("Resultado: IDH ALTO, Pegada ALTA. Nivel: CRITICO!");
      digitalWrite(LED_VERMELHO, HIGH);
    } else { //Se a pegada está dentro do limite sustentável.
      Serial.println("Resultado: IDH ALTO, Pegada BAIXA. Nivel: SUSTENTAVEL!");
      digitalWrite(LED_VERDE, HIGH);
    }
  } 
  else { // Se IDH for < 0.8,  a pegada de carbono é avaliada neste trecho.
    if (pegada > LIMITE_PEGADA_SUSTENTAVEL) { /*Se a pegada está acima do limite sustentável.*/
      Serial.println("Resultado: IDH BAIXO, Pegada ALTA. Nivel: ALERTA!");
      digitalWrite(LED_LARANJA, HIGH);
    } else { //Se a pegada está dentro do limite sustentável.
      Serial.println("Resultado: IDH BAIXO, Pegada BAIXA. Nivel: EM DESENVOLVIMENTO.");
      digitalWrite(LED_AMARELO, HIGH);
    }
  }
  
  delay(5000); //Espera 5000ms.
  
//Todos os LEDs são desligados.
  digitalWrite(LED_VERDE, LOW);
  digitalWrite(LED_AMARELO, LOW);
  digitalWrite(LED_LARANJA, LOW);
  digitalWrite(LED_VERMELHO, LOW);
}
