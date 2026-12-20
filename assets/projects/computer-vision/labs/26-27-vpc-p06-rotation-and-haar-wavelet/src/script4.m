x = double(imread('barbara.png'));
output = wavelet2Dbackward_rec(wavelet2Dforward_rec(x, 3), 3);
imshow(uint8(output));
