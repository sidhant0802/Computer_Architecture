ldc start
a2sp

; n = 7
ldc 7
ldc n
stnl 0

; sum = 0
ldc 0
ldc sum
stnl 0

loop:
ldc n
ldnl 0
brz done        ; if n == 0 → stop

; sum = sum + n
ldc sum
ldnl 0
ldc n
ldnl 0
add
ldc sum
stnl 0

; n = n - 1
ldc n
ldnl 0
adc -1
ldc n
stnl 0

br loop

done:
HALT

; -------- DATA --------
start: data 1000
n:     data 0
sum:   data 0