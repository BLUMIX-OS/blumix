#ifndef __PORTS_HPP
#define __PORTS_HPP

#include <stdint.h>

class Port {
  protected:
    uint16_t port;
    Port(uint16_t port);
    virtual ~Port() = default;
};

class Port8Bit : public Port {
  public:
    Port8Bit(uint16_t port);
    virtual uint8_t Read();
    virtual void Write(uint8_t value);
};

class Port8BitSlow : public Port8Bit {
  public:
    Port8BitSlow(uint16_t port);
    virtual void Write(uint8_t value) override;
};

class Port16Bit : public Port {
  public:
    Port16Bit(uint16_t port);
    virtual uint16_t Read();
    virtual void Write(uint16_t value);
};

class Port32Bit : public Port {
  public:
    Port32Bit(uint16_t port);
    virtual uint32_t Read();
    virtual void Write(uint32_t value);
};

#endif