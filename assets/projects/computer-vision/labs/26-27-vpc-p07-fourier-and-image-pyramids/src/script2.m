% Goal 2: disk filters

N = 240;

[X,Y] = meshgrid([0.5:N-0.5]-N/2, [0.5:N-0.5]-N/2);
R = sqrt(X.^2+Y.^2);
lpf = R < N/8;                      % low-pass
hpf = 1 - lpf;                      % high-pass
bpf = (R < N/8) - (R < N/16);       % band-pass (ring)
brf = 1 - bpf;                      % band-reject

figure;
subplot(1,4,1); imshow(lpf); title('Low-pass');
subplot(1,4,2); imshow(hpf); title('High-pass');
subplot(1,4,3); imshow(bpf); title('Band-pass');
subplot(1,4,4); imshow(brf); title('Band-reject');

f = imread("pout.tif");
f = im2double(f);
f = f(1:N,1:N);
F = fft2(f);

filtered_lp = real(ifft2(F .* fftshift(lpf)));
filtered_hp = real(ifft2(F .* fftshift(hpf)));
filtered_bp = real(ifft2(F .* fftshift(bpf)));
filtered_br = real(ifft2(F .* fftshift(brf)));

figure;
subplot(1,3,1); imshow(filtered_lp, []); title('Low-pass');
subplot(1,3,2); imshow(filtered_hp, []); title('High-pass');
subplot(1,3,3); imshow(filtered_lp + filtered_hp, []); title('Sum low + high');

figure
subplot(1,3,1); imshow(filtered_bp, []); title('Band-pass');
subplot(1,3,2); imshow(filtered_br, []); title('Band-reject');
subplot(1,3,3); imshow(filtered_bp + filtered_br, []); title('Sum band + reject');
