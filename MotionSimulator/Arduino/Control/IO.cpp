#include "global.h"

IO::IO()
{
  //
}

void IO::Initialize()
{
  m_OutputBuffer = 0;
  m_InputBuffer = 0;  
}

void IO::Process()
{
#ifdef _USE_IOBUFFER
  m_InputBuffer = 0;
  m_InputBuffer |= digitalRead(m_MODE_SW) << m_MODE_SW;
  m_InputBuffer |= digitalRead(m_START_SW) << m_START_SW;
  m_InputBuffer |= digitalRead(m_STOP_SW) << m_STOP_SW;
  m_InputBuffer |= digitalRead(m_JOG_UP_SW) << m_JOG_UP_SW;
  m_InputBuffer |= digitalRead(m_JOG_DOWN_SW) << m_JOG_DOWN_SW;
  m_InputBuffer |= digitalRead(m_ENTER_SW) << m_ENTER_SW;
  m_InputBuffer |= digitalRead(m_ESC_SW) << m_ESC_SW;

  digitalWrite(m_AUTO_LAMP,m_OutputBuffer & m_AUTO_LAMP);
  digitalWrite(m_RUN_LAMP,m_OutputBuffer & m_RUN_LAMP);
  digitalWrite(m_ERROR_LAMP,m_OutputBuffer & m_ERROR_LAMP);
#else
  return;
#endif
}
void IO::SetDigitalOutput(int No,bool Value)
{
  if(Value) m_OutputBuffer |= (1 << No);
  else m_OutputBuffer &= (0xff ^ (1 << No));
}

bool IO::GetDigitalInput(int No)
{
  return m_InputBuffer & (1 << No);
}

