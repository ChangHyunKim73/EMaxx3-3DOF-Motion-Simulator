#include "global.h"

MotionControl gMotion;
IO            gIO;
float ScaleMap(float Value,float SourceMin,float SourceMax,float TargetMin,float TargetMax)
{
  float swap;
  if(TargetMin > TargetMax){
    swap = TargetMin;
    TargetMin = TargetMax;
    TargetMax = swap;
    swap = SourceMin;
    SourceMin = SourceMax;
    SourceMax = swap;
  }
  
  float SourceRange = SourceMax - SourceMin;
  float TargetRange = TargetMax - TargetMin;
  float ratio = (Value - SourceMin) / SourceRange;
  float TargetValue = ratio * TargetRange + TargetMin;
  
  return TargetValue;
}

int _gStringToInteger(byte *pString)
{
  int IntValue = 0,retVal,sign;
  if(*pString == '-'){
    pString++;
    sign = -1;
  }else sign = 1;
  while(*pString){
    IntValue *= 10;
    retVal = _gCharToDigit(*pString++);
    if(retVal < 0) return 0;
    IntValue += retVal;
  }
  return (sign == 1 ? IntValue : -IntValue);
}

int _gStringToIntegerWithLength(byte *String,int Length)
{
  int IntValue = 0;
  while(Length-- > 0){
    IntValue *= 10;
    IntValue += _gCharToDigit(*String++);
  }
  return IntValue;
}

int _gCharToDigit(byte  ch)
{
  int v;
  if(ch >= '0' && ch <= '9') v = ch - '0';
  else if(ch >= 'A' && ch <= 'F') v = ch - 'A' + 10;
  else return -1;
  return v;
}

int _gHexToInteger(byte *String)
{
  int IntValue = 0;
  while(*String){
    IntValue <<= 4;
    IntValue += _gCharToDigit(*String++);
  }
  return IntValue;
}

int _gHexToIntegerWithLength(byte *String,int Length)
{
  int IntValue = 0;
  while(Length-- > 0){
    IntValue <<= 4;
    IntValue += _gCharToDigit(*String++);
  }
  return IntValue;
}

