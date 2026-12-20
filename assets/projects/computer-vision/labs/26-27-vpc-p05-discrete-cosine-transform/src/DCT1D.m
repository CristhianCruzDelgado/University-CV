function base = DCT1D(k, N)
    % 1D DCT basis of k half cycles and length N, with norm 1
    n = 0:N-1;
    if k == 0
        base = sqrt(1/N) * cos(pi/N * (n + 0.5) * k);
    else
        base = sqrt(2/N) * cos(pi/N * (n + 0.5) * k);
    end
end
