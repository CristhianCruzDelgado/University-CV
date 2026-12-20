% Goal 1a: real and imaginary parts

f = imread("pout.tif");
f = im2double(f);
F = fft2(f);

% Part 1: real and imaginary

figure;
subplot(1,2,1); imshow(fftshift(log(abs(F)+eps)), []); title('Centered log|F|');
subplot(1,2,2); imshow(fftshift(angle(F)), []); title('Centered phase');

figure;
subplot(1,2,1); imshow(fftshift(log(abs(real(F))+eps)), []); title('log|real(F)|');
subplot(1,2,2); imshow(fftshift(log(abs(imag(F))+eps)), []); title('log|imag(F)|');

% Parts 2 and 3: inverse transform of each part on its own

fr = real(ifft2(real(F)));
fi = real(ifft2(1j * imag(F)));

figure;
subplot(1,3,1); imshow(fr); title('ifft2(real(F))');
subplot(1,3,2); imshow(fi, []); title('ifft2(j*imag(F))');
subplot(1,3,3); imshow(fr + fi); title('Sum of both');

% Goal 1b: swap of magnitude and phase

g = rgb2gray(imread("peppers.png"));
g = g(1:291, 1:240);
G = fft2(g);

absF = abs(F);
angleF = angle(F);
absG = abs(G);
angleG = angle(G);
magnitudeF_phaseG = real(ifft2(absF .* exp(1j*angleG)));
magnitudeG_phaseF = real(ifft2(absG .* exp(1j*angleF)));

figure;
subplot(2,2,1); imshow(f); title('f (pout)');
subplot(2,2,2); imshow(g); title('g (peppers)');
subplot(2,2,3); imshow(magnitudeF_phaseG, []); title('Magnitude of f, phase of g');
subplot(2,2,4); imshow(magnitudeG_phaseF, []); title('Magnitude of g, phase of f');
