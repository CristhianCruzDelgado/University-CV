I = im2double(imread('cameraman.tif'));
[Ny, Nx] = size(I);
bil3 = imresize(I, 3, 'bilinear');
bil5 = imresize(I, 5, 'bilinear');
hann3 = interpolateHann(I, 3);
hann5 = interpolateHann(I, 5);
bilinearOverlay = overlay(bil5, bil3, I);
hannOverlay = overlay(hann5, hann3, I);

figure('Name', 'Overlay of interpolations', 'Color', 'w');

subplot(1, 2, 1);
imshow(bilinearOverlay, [0 1]);
title('Bilinear: x5, x3 and original');

subplot(1, 2, 2);
imshow(hannOverlay, [0 1]);
title('2D Hann: x5, x3 and original');

fprintf('Original: [%d x %d]\n', Ny, Nx);
fprintf('Bilinear x3: [%d x %d], x5: [%d x %d]\n', size(bil3), size(bil5));
fprintf('Hann     x3: [%d x %d], x5: [%d x %d]\n', size(hann3), size(hann5));

function output = overlay(large, medium, small)
    output = large;
    for im = {medium, small}
        img = im{1};
        img(:, end) = 0;
        img(1, :) = 0;
        [h, w] = size(img);
        output(end-h+1:end, 1:w) = img;
    end
end
