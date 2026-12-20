N = 8;
bases = zeros(N*N);
r = 1:N;
for l = 0:N-1
    for k = 0:N-1
        bases(l*N + r, k*N + r) = DCT2D(k, l, N);
    end
end

figure;
imshow(imresize(-bases, 8, 'nearest'), []);
