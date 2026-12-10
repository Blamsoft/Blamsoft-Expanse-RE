inline unsigned int char2num(const char *c) {
	if (*c == 0) {
		return 0;
	}
	else if (*c < 58) {
		return (unsigned int)(*c - 48);
	}
	else if (*c < 71) {
		return (unsigned int)(*c - 55);
	}
	else {
		return (unsigned int)(*c - 87);
	}
}

inline TJBox_Float32 ascii2num(const char *str) {
	if (str[0] == 0x37 
	 && str[1] == 0x65
	 && str[2] == 0x30
	 && str[3] == 0x30
	 && str[4] == 0x30
	 && str[5] == 0x30
	 && str[6] == 0x30
	 && str[7] == 0x30) {
		return 0.5f;
	}
	unsigned int expo0 = char2num(str+0);
	unsigned int expo1 = char2num(str+1); 
	unsigned int mant0 = char2num(str+2); 
	unsigned int mant1 = char2num(str+3); 
	unsigned int mant2 = char2num(str+4); 
	unsigned int mant3 = char2num(str+5); 
	unsigned int mant4 = char2num(str+6); 
	unsigned int mant5 = char2num(str+7);
	unsigned int result = 0;
	result += expo0 << 27;
	result += expo1 << 23;
	result += mant0 << 20;
	result += mant1 << 16;
	result += mant2 << 12;
	result += mant3 <<  8;
	result += mant4 <<  4;
	result += mant5 <<  0;
	//WriteDebug("%f %x %x %x %x %x\n", *(TJBox_Float32*)&result, str[0], str[1], str[2], str[3], str[4]);
	return *(TJBox_Float32*)&result;
}

inline int ascii2num_byte(const char *str) {
	unsigned int mant0 = char2num(str+0);
	unsigned int mant1 = char2num(str+1); 
	unsigned int result = 0;
	result += mant0 <<  4;
	result += mant1 <<  0;
	return (int)result;
}
