// project 17 complete
#define DATA   6                 // connect to pin 14 on the 74HC595
#define LATCH  8                 // connect to pin 12 on the 74HC595
#define CLOCK 10                 // connect to pin 11 on the 74HC595

int number = 0;
int answer = 0;

void setup()
{ 
  pinMode(LATCH, OUTPUT); // pin setup        
  pinMode(CLOCK, OUTPUT);
  pinMode(DATA, OUTPUT);
  Serial.begin(9600);
  randomSeed(analogRead(0));     // starting random number generator
  displayNumber(0);              
}
void displayNumber(byte a)
{
  // send byte to be displayed on the LEDs
  digitalWrite(LATCH, LOW);

  shiftOut(DATA, CLOCK, MSBFIRST, a);
  digitalWrite(LATCH, HIGH);
}

void getAnswer()
{
  // get player answer
  int z = 0;
  Serial.flush();
  while (Serial.available() == 0)
  {
   
  }
     while (Serial.available() > 0)
  {
    answer = answer * 10;
    z = Serial.read() - '0';
    answer = answer + z;
    delay(5);
  }
  Serial.print("You entered: ");
  Serial.println(answer);
}

void checkAnswer()
{
  // checking answer
  if (answer == number)    // correct
  {
    Serial.print("Correct! ");
    Serial.print(answer, BIN);
    Serial.print(" equals ");
    Serial.println(number);
    Serial.println();
  }
  else                    // (if answer doesn't = number then it = incorrect)
  {
    Serial.print("Incorrect, ");
    Serial.print(number, BIN);
    Serial.print(" equals ");
    Serial.println(number);
    Serial.println();    
  }
  answer = 0;
  delay(10000); 
}

void loop()
{
  number = random(256);  // generate the number for player to figure out
  displayNumber(number);
  Serial.println("What is the binary number in base 10? ");
  getAnswer();  
  checkAnswer();
}