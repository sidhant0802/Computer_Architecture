; Sum of first N natural numbers

        ldc 6
        stl 0          ; n

        ldc 0
        stl 1          ; sum

loop:   ldl 0
        brz end

        ldl 1
        ldl 0
        add
        stl 1

        ldl 0
        ldc 1
        sub
        stl 0

        br loop

end:    HALT 