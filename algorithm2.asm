; Sum of elements in an array

        ldc 5
        stl 0          ; n = number of elements

        ldc 0
        stl 1          ; sum = 0

        ldc arr
        stl 2          ; pointer to array

loop:   ldl 0
        brz end        ; if n == 0 stop

        ldl 2
        ldnl 0         ; load array element
        ldl 1
        add
        stl 1          ; sum = sum + arr[i]

        ldl 2
        ldc 1
        add
        stl 2          ; move to next element

        ldl 0
        ldc 1
        sub
        stl 0          ; n = n - 1

        br loop

end:    HALT


arr:    data 2
        data 4
        data 6
        data 8
        data 10