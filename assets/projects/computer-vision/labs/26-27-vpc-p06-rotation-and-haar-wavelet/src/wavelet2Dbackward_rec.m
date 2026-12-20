function output = wavelet2Dbackward_rec(x, levels)
    % Inverse of wavelet2Dforward_rec

    if levels == 0
        output = x;
        return
    end

    [Ny, Nx] = size(x);
    x(1:Ny/2, 1:Nx/2) = wavelet2Dbackward_rec(x(1:Ny/2, 1:Nx/2), levels-1);
    output = wavelet2Dbackward(x);
end
