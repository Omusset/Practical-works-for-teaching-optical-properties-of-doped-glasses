/*

*/



#define CW_Mode       10 //sortie contin , diode laser allumée 
#define Pulse_Mode    11 //sortie en mode pulsé, diode laser en pulsée
#define Output_Pulse  5 //sortie  vers oscillo
#define Output_Diode  6 //sortie vers alimentation diode laser
#define Freq_out      A0 // entrée tension fréquence 1 à 200Hz
#define Rapp_Cycl     A1 // entrée tension rapport cyclique 10 à 90%

int  Frequence = 0;
int  Rapport_cyclique = 0;

float duree_haut;
float duree_bas;

float frequency;
float dutycycle;
float periode;

void setup()
{
  Serial.begin(115200);
  //set pin modes
  pinMode(CW_Mode, INPUT_PULLUP);
  pinMode(Pulse_Mode, INPUT_PULLUP);
  pinMode(Output_Pulse, OUTPUT);
  pinMode(Output_Diode, OUTPUT);
  
  digitalWrite(Output_Pulse,LOW); 
  digitalWrite(Output_Diode,LOW); 

  Frequence = analogRead(Freq_out);
  Rapport_cyclique = analogRead(Rapp_Cycl);
  
  delayMicroseconds(1000); 
}

void loop()
{ 
  Serial.print ("Pulse_Mode = ");
  Serial.println(digitalRead(Pulse_Mode));
  
  if (digitalRead(CW_Mode)==1)
  {
   digitalWrite(Output_Pulse,HIGH);
   digitalWrite(Output_Diode,HIGH);
  }
  
  if (digitalRead(Pulse_Mode)==1)
  {
   Frequence = analogRead(Freq_out);
   Rapport_cyclique = analogRead(Rapp_Cycl);
   
  
   
   frequency = map(Frequence, 0,1023, 1, 200); // fréquence de tir de 1 à 200Hz
   dutycycle = map(Rapport_cyclique, 0,1023,1,99); // rapport cyclique de 1 à 99%
   periode = ((1/frequency)*1000); // calcul de la période en microsecondes

   
   duree_haut = (periode*dutycycle)/100;//*(dutycycle/100); // calcul de la durée de l'état haut
   duree_bas = (periode*(100-dutycycle))/100;//*((1-dutycycle)/100); // calcul de la durée à l'état bas
  
   digitalWrite(Output_Pulse,HIGH);
   digitalWrite(Output_Diode,HIGH);
   delay(duree_haut);
   digitalWrite(Output_Pulse,LOW);
   digitalWrite(Output_Diode,LOW);
   delay(duree_bas);
  } 
 
}
