ldc start
a2sp

ldc 0
ldc a
stnl 0

ldc 1
ldc b
stnl 0

ldc 0
ldc i
stnl 0

loop:
ldc n
ldnl 0
ldc i
ldnl 0
sub
brz done
brlz done

ldc a
ldnl 0
ldc b
ldnl 0
add
ldc temp
stnl 0

ldc b
ldnl 0
ldc a
stnl 0

ldc temp
ldnl 0
ldc b
stnl 0

ldc i
ldnl 0
adc 1
ldc i
stnl 0

br loop

done:
ldc a
ldnl 0
ldc ans
stnl 0

HALT

start: data 1000
n:     data 10
a:     data 0
b:     data 0
i:     data 0
temp:  data 0
ans:   data 0