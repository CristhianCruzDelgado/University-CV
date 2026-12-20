function [res] = insertZeros2D(I, M)
    % Enlarges I by a factor of M+1, inserting M zeros between samples in both
    % directions.

    [Ny, Nx] = size(I);
    res = zeros(Ny*(M+1), Nx*(M+1));
    res(round(M/2)+1:M+1:end, round(M/2)+1:M+1:end) = I;
end
