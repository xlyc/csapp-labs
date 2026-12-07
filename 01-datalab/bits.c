/*
 * CS:APP Data Lab
 *
 * xlyc
 *
 * bits.c - Source file with your solutions to the Lab.
 *          This is the file you will hand in to your instructor.
 *
 * WARNING: Do not include the <stdio.h> header; it confuses the dlc
 * compiler. You can still use printf for debugging without including
 * <stdio.h>, although you might get a compiler warning. In general,
 * it's not good practice to ignore compiler warnings, but in this
 * case it's OK.
 */

#if 0
/*
 * Instructions to Students:
 *
 * STEP 1: Read the following instructions carefully.
 */

You will provide your solution to the Data Lab by
editing the collection of functions in this source file.

INTEGER CODING RULES:
 
  Replace the "return" statement in each function with one
  or more lines of C code that implements the function. Your code 
  must conform to the following style:
 
  int Funct(arg1, arg2, ...) {
      /* brief description of how your implementation works */
      int var1 = Expr1;
      ...
      int varM = ExprM;

      varJ = ExprJ;
      ...
      varN = ExprN;
      return ExprR;
  }

  Each "Expr" is an expression using ONLY the following:
  1. Integer constants 0 through 255 (0xFF), inclusive. You are
      not allowed to use big constants such as 0xffffffff.
  2. Function arguments and local variables (no global variables).
  3. Unary integer operations ! ~
  4. Binary integer operations & ^ | + << >>
    
  Some of the problems restrict the set of allowed operators even further.
  Each "Expr" may consist of multiple operators. You are not restricted to
  one operator per line.

  You are expressly forbidden to:
  1. Use any control constructs such as if, do, while, for, switch, etc.
  2. Define or use any macros.
  3. Define any additional functions in this file.
  4. Call any functions.
  5. Use any other operations, such as &&, ||, -, or ?:
  6. Use any form of casting.
  7. Use any data type other than int.  This implies that you
     cannot use arrays, structs, or unions.

 
  You may assume that your machine:
  1. Uses 2s complement, 32-bit representations of integers.
  2. Performs right shifts arithmetically.
  3. Has unpredictable behavior when shifting if the shift amount
     is less than 0 or greater than 31.


EXAMPLES OF ACCEPTABLE CODING STYLE:
  /*
   * pow2plus1 - returns 2^x + 1, where 0 <= x <= 31
   */
  int pow2plus1(int x) {
     /* exploit ability of shifts to compute powers of 2 */
     return (1 << x) + 1;
  }

  /*
   * pow2plus4 - returns 2^x + 4, where 0 <= x <= 31
   */
  int pow2plus4(int x) {
     /* exploit ability of shifts to compute powers of 2 */
     int result = (1 << x);
     result += 4;
     return result;
  }

FLOATING POINT CODING RULES

For the problems that require you to implement floating-point operations,
the coding rules are less strict.  You are allowed to use looping and
conditional control.  You are allowed to use both ints and unsigneds.
You can use arbitrary integer and unsigned constants. You can use any arithmetic,
logical, or comparison operations on int or unsigned data.

You are expressly forbidden to:
  1. Define or use any macros.
  2. Define any additional functions in this file.
  3. Call any functions.
  4. Use any form of casting.
  5. Use any data type other than int or unsigned.  This means that you
     cannot use arrays, structs, or unions.
  6. Use any floating point data types, operations, or constants.


NOTES:
  1. Use the dlc (data lab checker) compiler (described in the handout) to 
     check the legality of your solutions.
  2. Each function has a maximum number of operations (integer, logical,
     or comparison) that you are allowed to use for your implementation
     of the function.  The max operator count is checked by dlc.
     Note that assignment ('=') is not counted; you may use as many of
     these as you want without penalty.
  3. Use the btest test harness to check your functions for correctness.
  4. Use the BDD checker to formally verify your functions
  5. The maximum number of ops for each function is given in the
     header comment for each function. If there are any inconsistencies 
     between the maximum ops in the writeup and in this file, consider
     this file the authoritative source.

/*
 * STEP 2: Modify the following functions according the coding rules.
 * 
 *   IMPORTANT. TO AVOID GRADING SURPRISES:
 *   1. Use the dlc compiler to check that your solutions conform
 *      to the coding rules.
 *   2. Use the BDD checker to formally verify that your solutions produce 
 *      the correct answers.
 */

#endif
// 1
/*
 * bitXor - x^y using only ~ and &
 *   Example: bitXor(4, 5) = 1
 *   Legal ops: ~ &
 *   Max ops: 14
 *   Rating: 1
 */
int bitXor(int x, int y) {
    int res = ~(~(~x & y) & ~(x & ~y));
    return res;
}
/*
 * tmin - return minimum two's complement integer
 *   Legal ops: ! ~ & ^ | + << >>
 *   Max ops: 4
 *   Rating: 1
 */
int tmin(void) {
    return 1 << 31;
}
// 2
/*
 * isTmax - returns 1 if x is the maximum, two's complement number,
 *     and 0 otherwise
 *   Legal ops: ! ~ & ^ | +
 *   Max ops: 10
 *   Rating: 1
 */
int isTmax(int x) {
    int flag1 = !((x + 1) ^ (~x));
    int flag2 = !!(x + 1);
    return flag1 & flag2;
}
/*
 * allOddBits - return 1 if all odd-numbered bits in word set to 1
 *   where bits are numbered from 0 (least significant) to 31 (most significant)
 *   Examples allOddBits(0xFFFFFFFD) = 0, allOddBits(0xAAAAAAAA) = 1
 *   Legal ops: ! ~ & ^ | + << >>
 *   Max ops: 12
 *   Rating: 2
 */
int allOddBits(int x) {
    int mask = 0xAA,flag;
    mask = (mask<<8) + mask;
    mask = (mask<<16) + mask;
    flag = !((x & mask) ^ mask);
    return flag;
}
/*
 * negate - return -x
 *   Example: negate(1) = -1.
 *   Legal ops: ! ~ & ^ | + << >>
 *   Max ops: 5
 *   Rating: 2
 */
int negate(int x) {
    int res = ~x + 1;
    return res;
}
// 3
/*
 * isAsciiDigit - return 1 if 0x30 <= x <= 0x39 (ASCII codes for characters '0' to '9')
 *   Example: isAsciiDigit(0x35) = 1.
 *            isAsciiDigit(0x3a) = 0.
 *            isAsciiDigit(0x05) = 0.
 *   Legal ops: ! ~ & ^ | + << >>
 *   Max ops: 15
 *   Rating: 3
 */
int isAsciiDigit(int x) {
    int mask, flag1, flag2;
    mask = 1 << 31;
    flag1 = !((~0x30 + 1 + x) & mask);
    flag2 = !((~x + 1 + 0x39) & mask);
    return flag1 & flag2;
}
/*
 * conditional - same as x ? y : z
 *   Example: conditional(2,4,5) = 4
 *   Legal ops: ! ~ & ^ | + << >>
 *   Max ops: 16
 *   Rating: 3
 */
int conditional(int x, int y, int z) {
    int mask = ~(!!x) + 1;
    int res = (y & mask) | (z & ~mask);
    return res;
}
/*
 * isLessOrEqual - if x <= y  then return 1, else return 0
 *   Example: isLessOrEqual(4,5) = 1.
 *   Legal ops: ! ~ & ^ | + << >>
 *   Max ops: 24
 *   Rating: 3
 */
int isLessOrEqual(int x, int y) {
    int mask = 1 << 31;
    int nege_x = ~x + 1;
    int flag1 = !((nege_x + y) & mask);

    // if(-x == y) flag2=1; else flag2=0;
    int flag2 = !(nege_x ^ y);

    // if(x>=0 && y<0) flag3=0; else flag3=1;
    int flag3 = !(!(mask & x) & !!(mask & y));

    // if(x<0 && y>=0) flag4=1; else flag4=0;
    int flag4 = !(mask & y) & !!(mask & x);

    return (flag1 | flag2 | flag4) & flag3;
}
// 4
/*
 * logicalNeg - implement the ! operator, using all of
 *              the legal operators except !
 *   Examples: logicalNeg(3) = 0, logicalNeg(0) = 1
 *   Legal ops: ~ & ^ | + << >>
 *   Max ops: 12
 *   Rating: 4
 */
int logicalNeg(int x) {
    // 提取+x,-x的符号位(注意这里是算术右移)，一般情况这两者的和
    // ==0，则x=0；==-1，则x!=0
    // 特殊情况就是 TMIN ，其 -TMIN=~TMIN+1=TMIN，故符号位的和为 -2
    // 用flag3可排除TMIN的情况：if(x==TMIN) flag1&flag2=-1; else ...=0;
    int flag1 = x >> 31;
    int flag2 = (~x + 1) >> 31;
    int flag3 = ~(flag1 & flag2) + 1;
    int res = flag1 + flag2 + 1 + flag3;
    return res;
}
/* howManyBits - return the minimum number of bits required to represent x in
 *             two's complement
 *  Examples: howManyBits(12) = 5
 *            howManyBits(298) = 10
 *            howManyBits(-5) = 4
 *            howManyBits(0)  = 1
 *            howManyBits(-1) = 1
 *            howManyBits(0x80000000) = 32
 *  Legal ops: ! ~ & ^ | + << >>
 *  Max ops: 90
 *  Rating: 4
 */
int howManyBits(int x) {
    // x < 0，假设从左往右第一个0在k位，则 bit_need = k+1
    // x > 0，假设从左往右第一个1在k位，则 bit_need = k+1
    // 将负数取反后，可认为现在的都是正数，不影响负数需要的最小位数判断
    // 也就是说要找到一个正确的划分1，这个1的左侧全是0。这个1即为从x最高位到最低位第一个1

    // 利用x>>31构造全0或者全1，x>=0则mask为0;x<0则mask为111...111，-1
    int mask, handle_0, flag1, flag2, flag3, flag4, flag5;
    mask = x >> 31;
    x = (~x & mask) | (x & ~mask);
    // handle = x==0? -1 : 0;  为了处理x=0时直接+2会输出2，需要纠正其为1
    handle_0 = ~(!(x ^ 0)) + 1;

    // flag1= 高16位有1? 1 : 0
    flag1 = !!(x >> 16);
    x = x >> (flag1 << 4);
    // 这里很巧妙：
    // - 如果x高16位有1，那么x会右移16舍弃低16位，现在flag2= 高8位有1? 1:0
    // - 如果x高16位全是0，那么x不变，现在flag2= 高24位有1? 1:0
    flag2 = !!(x >> 8);
    x = x >> (flag2 << 3);
    flag3 = !!(x >> 4);
    x = x >> (flag3 << 2);
    flag4 = !!(x >> 2);
    x = x >> (flag4 << 1);
    flag5 = !!(x >> 1);
    x = x >> flag5;

    // 最后bit_need的计算方式是：
    // 如果高16位有1，那么意味着分界1不在低16位，故x最小位数表示肯定有低16位，bit_need=16;
    // 如果高8位有1，那么意味着分界1不在低24位，故x最小位数表示肯定有低24位，bit_need=16+8;
    // ......
    // 最后还需要分界1 和 符号位这两位，bit_need+=2；（注意，如果x==0那么需要+2-1=1）
    return (flag1 << 4) + (flag2 << 3) + (flag3 << 2) + (flag4 << 1) + flag5 + 2 + handle_0;
}
// float
/*
 * floatScale2 - Return bit-level equivalent of expression 2*f for
 *   floating point argument f.
 *   Both the argument and result are passed as unsigned int's, but
 *   they are to be interpreted as the bit-level representation of
 *   single-precision floating point values.
 *   When argument is NaN, return argument
 *   Legal ops: Any integer/unsigned operations incl. ||, &&. also if, while
 *   Max ops: 30
 *   Rating: 4
 */
unsigned floatScale2(unsigned uf) {
    // 用分支处理是合理的，因为底层硬件也是对 denorm,norm,特殊值 分情况处理的
    unsigned sign_bit = uf>>31;
    unsigned exp = (uf>>23) & ((1<<8) - 1);
    unsigned frac = uf & ((1<<23)-1);
    // ∞*2=∞，NaN*2=NaN
    if(exp == 0xFF) return uf; 
    else if(exp == 0) frac<<=1;
        // 如果左移后进位到第23位(即 1<=M<2),由denorm变为norm (1.frac')：
        // E保持 1-Bias 不变!只需将exp从0变为1,并清除第23位的显式1(交给norm隐含的前导1)       
        // 所以这里直接带着进位加回去就行！frac在第23位(位从0开始)的进位1一加,就相当于exp+1从0变1了
    else {
        exp++;
        // overflow为∞，注意∞的frac为0
        if(exp == 0xFF) {
            exp = 0xFF;
            frac = 0;
        }
    }
    // +- 运算优先级比移位高，要加括号
    return (sign_bit<<31) + (exp<<23) + frac;
}
/*
 * floatFloat2Int - Return bit-level equivalent of expression (int) f
 *   for floating point argument f.
 *   Argument is passed as unsigned int, but
 *   it is to be interpreted as the bit-level representation of a
 *   single-precision floating point value.
 *   Anything out of range (including NaN and infinity) should return
 *   0x80000000u.
 *   Legal ops: Any integer/unsigned operations incl. ||, &&. also if, while
 *   Max ops: 30
 *   Rating: 4
 */
int floatFloat2Int(unsigned uf) {
    unsigned sign_bit = uf>>31;
    unsigned exp = (uf>>23) & ((1<<8) - 1);
    unsigned frac = uf & ((1<<23)-1);
    
    if(exp==0xFF) return 0x80000000u;
    else if(exp==0 || exp<127) return 0;
    else {
        // E = exp-bias = exp-0x7F,bias = 0111 1111
        // 只保留frac最高的E位，再加上前导1(权重为 2^E),这是res的绝对值
        unsigned E = exp - 0x7F;
        int abs_res;
        // 注意E的范围。(1.frac)*2^E (即为小数点右移E位)即为abs_int
        // 32位int能表示的范围为 [-2^31, 2^31-1],除了TMIN(1000...0000)外 abs<=2^31-1
        // 所以除TMIN外，二进制最高位的1只能最多出现在第30位，又因为本身超出范围就返回TMIN，所以刚好覆盖特殊情况 
        if(E>=31) return 0x80000000u;
        else if(E>23 && E<31) abs_res = (1<<E) + (frac<<(E-23)); 
        else abs_res = (1<<E) + (frac>>(23-E));

        if(sign_bit) return ~abs_res+1;
        else return abs_res;
    }
}
/*
 * floatPower2 - Return bit-level equivalent of the expression 2.0^x
 *   (2.0 raised to the power x) for any 32-bit integer x.
 *
 *   The unsigned value that is returned should have the identical bit
 *   representation as the single-precision floating-point number 2.0^x.
 *   If the result is too small to be represented as a denorm, return
 *   0. If too large, return +INF.
 *
 *   Legal ops: Any integer/unsigned operations incl. ||, &&. Also if, while
 *   Max ops: 30
 *   Rating: 4
 */
unsigned floatPower2(int x) {
    // 最后一题是纯数学推导，详情请见00-notes下01-datalab的内容
    unsigned sign_bit=0, exp=0, frac=0;

    if(x>=-149 && x<=-127) frac = 1<<(x+149); 
    else if(x>=-126 && x<=127) exp = x+127;
    else if(x>127) exp = 0xFF;

    return (sign_bit<<31) + (exp<<23) + frac;
}
