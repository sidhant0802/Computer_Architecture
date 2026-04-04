ldc start
a2sp

ldc 0
ldc i
stnl 0

ldc 0
ldc sum
stnl 0

loop:
ldc n
ldnl 0
ldc i
ldnl 0
sub
brz done
brlz done

ldc arr
ldc i
ldnl 0
add
ldnl 0

ldc sum
ldnl 0
add
ldc sum
stnl 0

ldc i
ldnl 0
adc 1
ldc i
stnl 0

br loop

done:
HALT

start: data 1000
n:     data 4
i:     data 0
sum:   data 0

arr:   data 3
       data 21
       data 12
       data 2