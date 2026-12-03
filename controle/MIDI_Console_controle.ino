#include <U8g2lib.h>

#define CS  6
#define RST  5
#define RS  4
#define SDAmega  51
#define SCKmega  52
#define botao_a 7
#define eixo_x A10
#define eixo_y A11
#define SW 8
int cont = 0;
int tcntn1 = 0;
int temp = 0;
int estado_x = 0; /* estado anterior*/
int estado_y = 0;


class botao{
  public:
  int porta;
  int est_botao(){
    pinMode(porta, INPUT_PULLUP);
   bool estado = digitalRead(porta);
   if(estado == LOW){
    return 1;
   } else {
    return 0;
   }

  }
}; 
botao A;



U8G2_ST7567_JLX12864_F_4W_HW_SPI 
tela(U8G2_R0,
CS,
RS,
RST

);
int analogico_y(){
  int leitura_y = analogRead(eixo_y);
  

  if(leitura_y >= 750){
    estado_y = 2;
    return 2;
  }
 else if(leitura_y <= 294){
    estado_y = 1;
    return 1;
  } else{
    return 0;
  }

 
}

int analogico_x(){
  int leitura_x = analogRead(eixo_x);

  if(leitura_x >= 750){
    estado_x = 2;
    return 2;
  }
 else if(leitura_x <= 294){
    estado_x = 1;
    return 1;
  } else {
  return 0;
  }
  
}



  void cobrinha(){
    int est_jogo = 0;
    
    int Cobra_x; /* da cobra*/
    Cobra_x = 10;
    int cobra_y;
    cobra_y = 20;
    int larg_x = 30;
    int larg_y = 2;
    int altura_x = 2;
    int altura_y = 0;;
    int giro = 0;
    int cobra_c_x;

    temp = 720;


    tela.drawFrame(0, 0, 128, 64);
    tela.drawBox(Cobra_x, cobra_y, larg_x, altura_x);
    est_jogo = 1;
    while(est_jogo == 1){
      do{
        tela.firstPage();
      tela.drawFrame(0, 0, 128, 64);
      if( giro == 0){
        tela.drawBox(Cobra_x, cobra_y, larg_x, altura_x);
        
      }
    
    if(giro == 2){
    tela.drawBox(cobra_c_x + larg_x, cobra_y, altura_x, altura_y);
    tela.drawBox(Cobra_x, cobra_y, larg_y, altura_x);
    }
    analogico_x();
    analogico_y();
    Serial.println(estado_y);
    
      if(cont >= temp){
        Serial.println("andou");
        if(estado_x == 2 && giro == 0){
          Cobra_x = Cobra_x + 3;
          cobra_c_x = Cobra_x;
          
        }
        if(estado_x == 1 && giro == 0){
          Cobra_x = Cobra_x - 3;
           cobra_c_x = Cobra_x;
        }
        if(estado_y == 2){
          altura_y = altura_y + 3;
          giro = 2;
          
        }
        
        cont = 0;
      }
      

      }while(tela.nextPage());
    }

  }
  


ISR(TIMER1_OVF_vect){//ISR é interrupção TIMER1 é o temporizador
  TCNT1 = tcntn1;
 
  
    cont++;
    
   


}


void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  
  tela.begin();
  pinMode(eixo_x, INPUT);
  pinMode(eixo_y, INPUT);
  A.porta = botao_a;
 
  TCCR1A = 0;
  TCCR1B = 0;
  tcntn1 = 60000;
  TCNT1 = tcntn1;
   TCCR1B |= (1 << CS10);
   TIMSK1 |= (1 << TOIE1);
  sei();


}

void loop() {
  // put your main code here, to run repeatedly:
  
 
  
 


 tela.firstPage();
 do{
 tela.setContrast(100);
  tela.setFont(u8g2_font_ncenB10_tr);
 
 
 tela.setDrawColor(100);
 cobrinha();

   
  

 } while(tela.nextPage());

}
