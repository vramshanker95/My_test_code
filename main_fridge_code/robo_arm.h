//  #,60,40,0,0,400,*
// #,0,0,0,0,200,*
#include <ESP32Servo.h>
Servo myservo;
int servoPin = 23;   //5
#define dirPin1   26    //12
#define PulsePin1 27   //13
#define dirPin2   21    //32
#define PulsePin2  22     //33

#define dirPin3  14   //25
#define PulsePin3   25    //27
float m1 = 0;
float m2 = 0;
float m3 = 0;
//float m4 = 0;
float m5 = 0;

//int angle1[4][5] = {{40,40,0,0,200},{-20,-20,-120,90,200},{30,60,0,90,200},{-50,-80,120,0,200}};
int angle1[7][5] = {{0, 0, 25, 0, 200}, { -30, -50, 0, 0, 200}, {10, 10, -115, 90, 200}, { -40, -40, 0, 90, 200}, {0, 0, -40, 90, 200}, {0, 0, 40, 0, 200}, {60, 80, 90, 0, 200}};
int angle2[7][5] = {{0, 0, 0, 0, 200}, { -40, -50, 0, 0, 200}, {0, 20, -90, 90, 200}, { -40, -30, 0, 90, 200}, {0, 0, -40, 90, 200}, {0, 0, 40, 0, 200}, {80, 50, 90, 0, 200}};

int angle3[7][5] = {{0, 0, 0, 0, 200}, { -40, -50, 0, 0, 200}, {0, 20, 90, 90, 200}, { -40, -30, 0, 90, 200}, {0, 0, 40, 90, 200}, {0, 0, -40, 0, 200}, {80, 50, -90, 0, 200}};
int angle4[7][5] = {{0, 0, -25, 0, 200}, { -30, -50, 0, 0, 200}, {10, 10, 115, 90, 200}, { -40, -40, 0, 90, 200}, {0, 0, 40, 90, 200}, {0, 0, -40, 0, 200}, {60, 80, -90, 0, 200}};

//--------------------------ArmMovement function --------------------------------------------------

void ArmMovement(int theta1, int theta2, int theta3, int theta4 , int delay_loop)
{
  float f1 = theta1;
  float f2 = theta2;
  float f3 = theta3;
  float f5 = theta4;
  int f = 1;
  int m = 0;
  float d1 = f1;
  float UpdatePulseperAngle1 = d1;
  d1 = (d1 * 10.53222) * 6;
  int rotation1 = round(d1);
  float d2 = f2;
  float UpdatePulseperAngle2 = d2;
  d2 = (d2 * 12.65555) * 7;
  int rotation2 = round(d2);
  float d3 = f3;
  float UpdatePulseperAngle3 = d3;
  d3 = (d3 * 11.85555) * 4;
  int rotation3 = round(d3);

  Serial.print(f1);
  Serial.print(",");
  Serial.print(f2);
  Serial.print(",");
  Serial.print(f3);
  Serial.print(",");
  //  Serial.print(f4);
  Serial.print(f5);
  Serial.print(",");
  Serial.print(delay_loop);
  Serial.println('\n');
  float ang1 = m1;
  float ang2 = m2;
  float ang3 = m3;
  for (int i = m; i < f; i ++)
  {
    ang1 = ang1 + UpdatePulseperAngle1;
    ang2 = ang2 + UpdatePulseperAngle2;
    ang3 = ang3 + UpdatePulseperAngle3;
    myservo.write(f5);
    delay(1000);

    //----------------  For Top motor---------------------------------.........

    if (d1 >= 0)   //   #----------------- Top motor c_wise ---------------.
    {

      digitalWrite(dirPin1, HIGH);
      for (int j = 0; j <= d1; j++)
      {
        digitalWrite(PulsePin1, HIGH);
        delayMicroseconds(delay_loop);
        digitalWrite(PulsePin1, LOW);
        delayMicroseconds(delay_loop);

      }
      delay(200);

    }
    else if (d1 < 0)           //      #----------------- Top motor cc_wise ---------------.
    {

      digitalWrite(dirPin1, LOW);
      for (int j = 0; j > d1; j--)
      {
        digitalWrite(PulsePin1, HIGH);
        delayMicroseconds(delay_loop);
        digitalWrite(PulsePin1, LOW);
        delayMicroseconds(delay_loop);
      }
      delay(200);

    }
    else
    {
      // digitalWrite(EN1,  HIGH);

      digitalWrite(dirPin1, LOW);
      digitalWrite(PulsePin1,  LOW);
      digitalWrite(PulsePin1, LOW);
    }

    //-------------------------------For Middle motor ---------------------------------.

    if (d2 >= 0)              //  #-----------------  Middle motor c_wise ---------------.
    {

      digitalWrite(dirPin2, HIGH);
      for (int j = 0; j < d2; j++)
      {
        digitalWrite(PulsePin2, HIGH);
        delayMicroseconds(delay_loop);
        digitalWrite(PulsePin2, LOW);
        delayMicroseconds(delay_loop);
      }
      delay(200);

    }
    else if (d2 < 0)         //   #----------------- Middle motor cc_wise ---------------.
    {

      digitalWrite(dirPin2, LOW);
      for (int j = 0; j > d2; j--)
      {
        digitalWrite(PulsePin2, HIGH);
        delayMicroseconds(delay_loop);
        digitalWrite(PulsePin2, LOW);
        delayMicroseconds(delay_loop);
      }
      delay(200);

    }
    else
    {
      digitalWrite(dirPin2, LOW);
      digitalWrite(PulsePin2, LOW);
      digitalWrite(PulsePin2, LOW);

    }

    //-------------------------------For Bottom motor ---------------------------------.

    if (d3 >= 0)         //  #----------------- Bottom  motor c_wise ---------------.
    {

      digitalWrite(dirPin3, HIGH);
      for (int j = 0; j < d3; j++)
      {
        digitalWrite(PulsePin3, HIGH);
        delayMicroseconds(delay_loop);
        digitalWrite(PulsePin3, LOW);
        delayMicroseconds(delay_loop);
      }
      delay(200);
    }

    else if (d3 < 0)         // #---------------- Bottom  motor cc_wise ---------------.
    {

      digitalWrite(dirPin3, LOW);
      for (int j = 0; j > d3; j--)
      {
        digitalWrite(PulsePin3, HIGH);
        delayMicroseconds(delay_loop);
        digitalWrite(PulsePin3, LOW);
        delayMicroseconds(delay_loop);
      }
      delay(200);

    }
    else
    {
      digitalWrite(dirPin3, LOW);
      digitalWrite(PulsePin3, LOW);
      digitalWrite(PulsePin3, LOW);

    }
  }
}
//void move_angle(char pos_data)
//{
// for (int i = 0; i < 7; i++)
//  {
//    char pos = pos_data ;
//    int theta1 = pos[i][0];
//    int theta2 = pos[i][1];
//    int theta3 = pos[i][2];
//    int theta4 = pos[i][3];
//    int delay_loop = pos[i][4];
//    ArmMovement(theta1, theta2, theta3, theta4, delay_loop);
//    delay(1000);
//  };
//}

void move1()
{
  for (int i = 0; i < 5; i++)
  {
    int theta1 = angle1[i][0];
    int theta2 = angle1[i][1];
    int theta3 = angle1[i][2];
    int theta4 = angle1[i][3];
    int delay_loop = angle1[i][4];
    ArmMovement(theta1, theta2, theta3, theta4, delay_loop);
    delay(1000);
  }
}

void move1_1()
{
  for (int i = 5; i < 7; i++)
  {
    int theta1 = angle1[i][0];
    int theta2 = angle1[i][1];
    int theta3 = angle1[i][2];
    int theta4 = angle1[i][3];
    int delay_loop = angle1[i][4];
    ArmMovement(theta1, theta2, theta3, theta4, delay_loop);
    delay(1000);
  }
}
void move2()
{
  for (int i = 0; i < 5; i++)
  {
    int theta1 = angle2[i][0];
    int theta2 = angle2[i][1];
    int theta3 = angle2[i][2];
    int theta4 = angle2[i][3];
    int delay_loop = angle2[i][4];
    ArmMovement(theta1, theta2, theta3, theta4, delay_loop);
    delay(1000);
  }
}

void move2_2()
{
  for (int i = 5; i < 7; i++)
  {
    int theta1 = angle2[i][0];
    int theta2 = angle2[i][1];
    int theta3 = angle2[i][2];
    int theta4 = angle2[i][3];
    int delay_loop = angle2[i][4];
    ArmMovement(theta1, theta2, theta3, theta4, delay_loop);
    delay(1000);
  }
}
void move3()
{
  for (int i = 0; i < 5; i++)
  {
    int theta1 = angle3[i][0];
    int theta2 = angle3[i][1];
    int theta3 = angle3[i][2];
    int theta4 = angle3[i][3];
    int delay_loop = angle3[i][4];
    ArmMovement(theta1, theta2, theta3, theta4, delay_loop);
    delay(1000);
  }
}
void move3_3()
{
  for (int i = 5; i < 7; i++)
  {
    int theta1 = angle3[i][0];
    int theta2 = angle3[i][1];
    int theta3 = angle3[i][2];
    int theta4 = angle3[i][3];
    int delay_loop = angle3[i][4];
    ArmMovement(theta1, theta2, theta3, theta4, delay_loop);
    delay(1000);
  }
}
void move4()
{
  for (int i = 0; i < 5; i++)
  {
    int theta1 = angle4[i][0];
    int theta2 = angle4[i][1];
    int theta3 = angle4[i][2];
    int theta4 = angle4[i][3];
    int delay_loop = angle4[i][4];
    ArmMovement(theta1, theta2, theta3, theta4, delay_loop);
    delay(1000);
  }
}

void move4_4()
{
  for (int i = 5; i < 7; i++)
  {
    int theta1 = angle4[i][0];
    int theta2 = angle4[i][1];
    int theta3 = angle4[i][2];
    int theta4 = angle4[i][3];
    int delay_loop = angle4[i][4];
    ArmMovement(theta1, theta2, theta3, theta4, delay_loop);
    delay(1000);
  }
}
