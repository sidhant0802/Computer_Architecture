; fibonacci series
 
        ldc 10        ; n = 10
        stl 0
        ldc 0         ; a = 0
        stl 1
        ldc 1         ; b = 1
        stl 2
loop:   ldl 0         ; load n
        brz end       ; if n == 0 stop
        ldl 1         ; A = a
        ldl 2         ; B = b
        add           ; A = a + b
        stl 3         ; c = a + b
        ldl 2         ; a = b
        stl 1
        ldl 3         ; b = c
        stl 2
        ldl 0
        ldc 1
        sub           ; n = n - 1
        stl 0
        br loop
end:    HALT