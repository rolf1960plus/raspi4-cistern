#ifndef __SERIALIFC_H__
#define __SERIALIFC_H__

// Header DATA_H DATA_L    SUM
//   0xFF   0x07   0xA1   0xA7
#define UART_HEADER  0xFF

class SerialReader {
public:
  SerialReader(const std::string& port, int baudRate);
  ~SerialReader();
  void process(void);

private:
  void read_serial(void);
  int fd;
  char acDistance[4];
  std::atomic<bool> running;
  std::atomic<int> serialData;
  std::thread serial_thread;
};

/*
class SerialIfc {
public:
  SerialIfc();
  ~SerialIfc();

  void serialInit(void);
  int getDistanceInMm(void);

  int m_iDistance = 0;

private:

};
*/
#endif
