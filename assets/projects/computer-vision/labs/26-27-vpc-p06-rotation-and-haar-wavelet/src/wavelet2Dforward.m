function output = wavelet2Dforward(x)
    A = x(1:2:end-1, 1:2:end-1);
    B = x(1:2:end-1, 2:2:end);
    C = x(2:2:end,   1:2:end-1);
    D = x(2:2:end,   2:2:end);

    X = 1/2*(A+B+C+D);
    Y = 1/2*(A+C-B-D);
    W = 1/2*(A+B-C-D);
    Z = 1/2*(-A+B+C-D);

    output = [X, Y; W, Z];
end
