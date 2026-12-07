### `floatPower2(int x)`源代码
```cpp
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
```
---
### 数学推导



* **float的bit pattern**：`sign` (1 bit) + `exp` (8 bits) + `frac` (23 bits)
* **偏置值**：$\text{Bias} = 2^{8-1} - 1 = 127$
* **符号位**：因为 $V = 2^x > 0$，所以恒有 $\text{sign} = 0$


我们分段来看这道题：

##### 1. 用norm表示

规格化数的数值公式为：
$$V = (-1)^0 \times (1.\text{frac})_2 \times 2^E = 2^x$$

由于 $2^x$ 本身就是 $2$ 的整数次幂，因此令尾数部分：
$$\text{frac} = 0 \implies 1.\text{frac} = 1$$

此时指数满足：
$$E = x$$

由规格化数阶码关系 $E = \text{exp} - \text{Bias} = \text{exp} - 127$，解得：
$$\text{exp} = x + 127$$

因为规格化数的阶码必须满足 $\text{exp} \in [1, 2^8 - 2] = [1, 254]$（用二进制来看，norm最小为 `0000 0001` ，norm最大为 `1111 1110`）：
$$1 \le x + 127 \le 254 \implies x \in [-126, 127]$$

* **结果**：`exp = x + 127`，`frac = 0`


##### 2. 用denorm表示

非规格化数中 $\text{exp} = 0$，真实指数固定为 $E = 1 - \text{Bias} = -126$，其值完全由 `frac` 决定：
$$V = (-1)^0 \times (0.\text{frac})_2 \times 2^{-126} = 2^x$$

两边同乘 $2^{126}$：
$$2^{x + 126} = (0.\text{frac})_2 = \frac{f_{22}f_{21}\dots f_1 f_0}{2^{23}} = \frac{\text{frac}}{2^{23}}$$

两边再同乘 $2^{23}$：
$$2^{x + 126 + 23} = 2^{x + 149} = \text{frac}$$

由于 `frac` 是一个 23 位无符号整数（范围 $[0, 2^{23} - 1]$），若要精确表示 $2$ 的幂，只能取 $2^0, 2^1, \dots, 2^{22}$。因此指数需满足：
$$0 \le x + 149 \le 22 \implies x \in [-149, -127]$$

* **结果**：`exp = 0`，`frac = 1 << (x + 149)`


##### 3. 下溢与上溢边界

根据上面的推导，其实下溢与上溢边界已经推出来了

* 下溢（$x < -149$）：小于float能表示的最小正数 $2^{-149}$（000...0001），返回 $+0.0$（`exp = 0, frac = 0`）
* 上溢（$x > 127$）：超出norm的最大范围，返回 $+\infty$（`exp = 0xFF, frac = 0`）


---

### 结果汇总

| $x$ 的范围 | 浮点数类型 | `sign` | `exp` | `frac` |
| :--- | :--- | :---: | :--- | :--- |
| $x < -149$ | 下溢为 $+0.0$ | `0` | `0` | `0` |
| $-149 \le x \le -127$ | 非规格化数 (`denorm`) | `0` | `0` | `1 << (x + 149)` |
| $-126 \le x \le 127$ | 规格化数 (`norm`) | `0` | `x + 127` | `0` |
| $x > 127$ | 上溢为 $+\infty$ | `0` | `0xFF` | `0` |
