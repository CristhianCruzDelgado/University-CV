function [x_down, residue] = pyrdown (x)
    % Applies a low-pass filter and halves the size. The residue is what is lost
    % when the reduced image is enlarged again (Laplacian pyramid).
    h = [1 2 1]/4;
    h = h'*h;
    prefilter = imfilter(x, h, 'replicate');
    x_down = prefilter(1:2:end, 1:2:end);
    residue = x - pyrup(x_down, zeros(size(x)));
end
