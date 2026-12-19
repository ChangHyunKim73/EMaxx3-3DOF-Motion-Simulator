#ifndef _IO_H

#define _IO_H

class IO{
public:
  IO();
  void Initialize();
  void Process();
  void SetDigitalOutput(int No,bool Value);
  bool GetDigitalInput(int No);

  //I/O buffer
  unsigned int m_OutputBuffer;
  unsigned int m_InputBuffer;
};

#endif

