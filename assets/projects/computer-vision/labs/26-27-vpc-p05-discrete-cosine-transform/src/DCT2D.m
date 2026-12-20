function base = DCT2D(k, l, N)
    % 2D DCT basis: l vertical half cycles (column) by k horizontal ones (row)

    cl = DCT1D(l, N);
    ck = DCT1D(k, N);
    base = cl' * ck;
end
