//defines.h

//Write an 8-bit value into a register starting from the specified bit position
#define WRITEBYTE(WORD,STARTBIT,BYTE)\
        WORD=((WORD&~(0XFF<<STARTBIT)) | (BYTE<<STARTBIT))

//Read the value of a single bit from a register
#define READBIT(WORD,BIT)  ((WORD>>BIT)&1)

//Set the specified bit in a register
#define SETBIT(WORD,BIT)  (WORD|=1<<BIT)

//Read 4 bits (nibble) from a register starting at the specified bit position
#define READNIBBLE(WORD,STARTBIT) ((WORD>>STARTBIT)&0x0F)

//Write a 4-bit value into a register starting from the specified bit position
#define WRITENIBBLE(WORD,STARTBIT,BYTE) \
        WORD=((WORD&~(0xF<<STARTBIT) | (BYTE)<<STARTBIT))
			
