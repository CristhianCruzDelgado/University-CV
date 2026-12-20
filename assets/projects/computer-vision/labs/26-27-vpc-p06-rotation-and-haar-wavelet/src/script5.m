LEVELS = 3;
PERCENTAGE = 30;

I = double(imread('barbara.png')) / 255;
s = wavelet2Dforward_rec(I, LEVELS);
sortedCoefs = sort(abs(s(:)), 'descend');
threshold = sortedCoefs(round(numel(s) * PERCENTAGE / 100));
mask = abs(s) > threshold;
sThresholded = s;
sThresholded(~mask) = 0;
rec = wavelet2Dbackward_rec(sThresholded, LEVELS);

figure('Name', 'Kept coefficients', 'Color', 'w');

subplot(1, 2, 1);
imshow(abs(s), [0 0.15]);
title('Original coefficients (|coef|)');

subplot(1, 2, 2);
imshow(~mask);
title(sprintf('Kept (black): %.1f %%', 100 * nnz(mask) / numel(mask)));

figure('Name', 'Reconstruction', 'Color', 'w');

subplot(1, 2, 1);
imshow(I, [0 1]);
title('Original');

subplot(1, 2, 2);
imshow(rec, [0 1]);
title(sprintf('Rebuilt with %d %% of the coefficients', PERCENTAGE));

fprintf('Threshold: %g\n', threshold);
fprintf('Kept coefficients: %d of %d\n', nnz(mask), numel(mask));
