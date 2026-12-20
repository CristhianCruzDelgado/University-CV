function output = wavelet2Dforward_rec(x, levels)
    % 2D Haar transform with 'levels' recursive levels.
    % The dimensions of x must be divisible by 2^levels.

    if levels == 0
        output = x;
        return
    end

    output = wavelet2Dforward(x);
    [Ny, Nx] = size(output);
    output(1:Ny/2, 1:Nx/2) = wavelet2Dforward_rec(output(1:Ny/2, 1:Nx/2), levels-1);
end
