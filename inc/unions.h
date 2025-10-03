/*
  GenDef.h
  General Definitions 
*/
	

union float_or_char{
			float f;
			unsigned char c[4];
			};

union long_or_char{
			long l;
			unsigned char c[4];
			};
	
union int_or_char	{
			short i;
			unsigned char c[2];
			};

union uint_or_uchar	{
			unsigned short i;
			unsigned char c[2];
			};

union long_or_int	{
			short i[2];
			unsigned long int l;
			};

union float_or_int{
			short i;
			float f;
			};

union float_or_ulong{
			float f;
			unsigned long ul;
			};


typedef  unsigned char     byte;
typedef  unsigned char     uchar;
//typedef  unsigned short    uint;
typedef  long              lint;
typedef  unsigned long     ulong;
