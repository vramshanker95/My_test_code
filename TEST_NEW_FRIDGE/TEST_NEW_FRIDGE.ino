//  #,90,90,400,*
//   #,0,0,100,*

#define dirPin1 12
#define stepPin1 13
#define dirPin2 32
#define stepPin2 33
#define switch1 18 /// s2
#define switch2 19 /// s3
#define switch3 2  // s1
#define switch4 4  // s4
int d = 0;
int delay_loop = 400;
void setup()
{
  Serial.begin(115200);
  pinMode(stepPin1, OUTPUT);
  pinMode(dirPin1, OUTPUT);
  pinMode(stepPin2, OUTPUT);
  pinMode(dirPin2, OUTPUT);
  pinMode(switch1, INPUT);
  pinMode(switch2, INPUT);
  pinMode(switch3, INPUT);
  pinMode(switch4, INPUT);
  delay(5000);
  reset_position();
  Serial.println("Not....");
}

void loop()
{
  if (Serial.available())
  {
    String str0 = Serial.readStringUntil(',');
    int str1 = Serial.readStringUntil('\n').toInt();
    Serial.print(str0);
    Serial.print(",");
    Serial.println(str1);
    Serial.println("B");
    reset_position();
    //    For Moving Up Down
    //----------------------
    if (str0 == "A")
    {
      d = 4800 * 2.22222222;
      farward_up(d);
      slider_main(str1);
    }
    else if (str0 == "B")
    {
      d = 3200 * 2.2222222222;
      farward_up(d);
      slider_main(str1);
    }
    else if (str0 == "C")
    {
      d = 1100 * 2.2222222;
      farward_up(d);
      slider_main(str1);
    }
    else if (str0 == "D")
    {
      d = 0;
      farward_up(d);
      slider_main(str1);
    }
    else
    {
      stop_ud();
    }
    delay(10000);
    reset_position();
    Serial.println("D");
    //----------------------
  }
}

void reset_position()
{
  Serial.println("Reseting All Positioin");
  while ( !digitalRead(switch1))
  {
    digitalWrite(dirPin1, LOW);
    digitalWrite(stepPin1, HIGH);
    delayMicroseconds(delay_loop);
    digitalWrite(stepPin1, LOW);
    delayMicroseconds(delay_loop);
  }
  while ( !digitalRead(switch2))
  {
    digitalWrite(dirPin2, LOW);
    digitalWrite(stepPin2, HIGH);
    delayMicroseconds(delay_loop);
    digitalWrite(stepPin2, LOW);
    delayMicroseconds(delay_loop);
  }
  Serial.println("Reset Done");
}


void farward_up(int d)
{
  digitalWrite(dirPin1, HIGH);
  for (int j = 0; j <= d; j++)
  {
    digitalWrite(stepPin1, HIGH);
    delayMicroseconds(delay_loop);
    digitalWrite(stepPin1, LOW);
    delayMicroseconds(delay_loop);
    if(digitalRead(switch3) == 1)
    {
      Serial.println("Stop ERROR");
      break;
    }
  }
}

void backward_down(int d)
{
  digitalWrite(dirPin1, LOW);
  for (int j = 0; j < d; j++)
  {
    digitalWrite(stepPin1, HIGH);
    delayMicroseconds(delay_loop);
    digitalWrite(stepPin1, LOW);
    delayMicroseconds(delay_loop);
    if(digitalRead(switch1) == 1)
    {
      Serial.println("Stop ERROR");
      break;
    }
  }
}
void stop_ud()
{
  digitalWrite(dirPin1, LOW);
  digitalWrite(stepPin1, LOW);
  delayMicroseconds(delay_loop);
  digitalWrite(stepPin1, LOW);
  delayMicroseconds(delay_loop);
}
void slider_f(int d)
{
  digitalWrite(dirPin2, HIGH);
  for (int j = 0; j < d; j++)
  {
    digitalWrite(stepPin2, HIGH);
    delayMicroseconds(delay_loop);
    digitalWrite(stepPin2, LOW);
    delayMicroseconds(delay_loop);
    if(digitalRead(switch4) == 1)
    {
      Serial.println("Stop ERROR");
      break;
    }
  }
}
void slider_b(int d)
{
  digitalWrite(dirPin2, LOW);
  for (int j = 0; j < d; j++)
  {
    digitalWrite(stepPin2, HIGH);
    delayMicroseconds(delay_loop);
    digitalWrite(stepPin2, LOW);
    delayMicroseconds(delay_loop);
    if(digitalRead(switch2) == 1)
    {
      Serial.println("Stop ERROR");
      break;
    }
  }
}

void slider_stop()
{
  digitalWrite(dirPin2, LOW);
  digitalWrite(stepPin2, HIGH);
  delayMicroseconds(delay_loop);
  digitalWrite(stepPin2, LOW);
  delayMicroseconds(delay_loop);
}
void slider_main(int str1)
{
  if (str1 == 1)
  {
    d = 4000;
    slider_f(d);
  }
  else if (str1 == 2)
  {
    d = 2500;
    slider_f(d);
  }
  else if (str1 == 3)
  {
    d = 1200;
    slider_f(d);
  }
  else if (str1 == 4)
  {
    d = 0;
    slider_f(d);
  }
  else
  {
    slider_stop();
  }
}
