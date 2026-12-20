figure;

N = 4;
for k = 0:N-1
    subplot(2, 2, k+1);
    stem(0:N-1, DCT1D(k, N), 'filled');
    ylim([-0.75 0.75]); title(sprintf('k = %d', k));
end
