function x_up = pyrup (x, residue)
    % Doubles the size inserting zeros, applies a low-pass filter (bilinear
    % interpolation) and adds the residue. The final size is that of the residue.
    up = zeros(size(x)*2);
    up(1:2:end,1:2:end) = x;
    h = [1 2 1]/2;
    h = h'*h;
    postfilter = imfilter(up, h);
    postfilter = postfilter(1:size(residue,1), 1:size(residue,2));
    x_up = postfilter + residue;
end
