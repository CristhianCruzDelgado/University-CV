figure;

subplot(2, 2, 1); mesh(DCT2D(0, 4, 16)); title('k = 0, l = 4, N = 16');
subplot(2, 2, 2); mesh(DCT2D(3, 2, 16)); title('k = 3, l = 2, N = 16');
subplot(2, 2, 3); mesh(DCT2D(0, 4, 64)); title('k = 0, l = 4, N = 64');
subplot(2, 2, 4); mesh(DCT2D(3, 2, 64)); title('k = 3, l = 2, N = 64');
