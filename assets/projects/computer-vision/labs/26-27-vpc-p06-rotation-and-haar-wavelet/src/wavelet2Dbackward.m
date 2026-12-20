function output = wavelet2Dbackward(x)
    X = x(1:end/2,     1:end/2);
    Y = x(1:end/2,     end/2+1:end);
    W = x(end/2+1:end, 1:end/2);
    Z = x(end/2+1:end, end/2+1:end);

    A = 1/2*(X+Y+W-Z);
    B = 1/2*(X-Y+W+Z);
    C = 1/2*(X+Y-W+Z);
    D = 1/2*(X-Y-W-Z);

    output = x*0;
    output(1:2:end-1, 1:2:end-1) = A;
    output(1:2:end-1, 2:2:end)   = B;
    output(2:2:end,   1:2:end-1) = C;
    output(2:2:end,   2:2:end)   = D;
end
