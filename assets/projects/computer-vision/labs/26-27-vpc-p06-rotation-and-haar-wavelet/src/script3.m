x = double(imread('barbara.png'));
output = wavelet2Dforward_rec(x, 3);
imshow(output, []);
