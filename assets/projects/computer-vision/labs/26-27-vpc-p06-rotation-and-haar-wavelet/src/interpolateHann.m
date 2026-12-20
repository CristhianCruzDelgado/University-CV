function output = interpolateHann(I, F)
    % Enlarges the image I by a factor of F, inserting zeros and smoothing with a
    % 2D Hann window.

    IX = insertZeros2D(I, F-1);
    w = hann(2*F+1);
    output = conv2(IX, w*w', "same");
end
