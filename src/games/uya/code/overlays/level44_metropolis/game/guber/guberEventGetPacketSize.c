int guberEventGetPacketSize_Metropolis(unsigned int *p) { return ((*p >> 4) & 0x3f) + 12; }
