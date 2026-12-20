I = double(imread('pout.tif'));
N = 8;

by = floor(size(I,1)/8);
bx = floor(size(I,2)/8);
ny = by*8;
nx = bx*8;
I = I(1:ny, 1:nx);
res = I*0;

% Analysis I -> res

r = 1:8;
for iy = 0:by-1
    for ix = 0:bx-1
        block = I(iy*8 +r, ix*8 +r) - 128;
        coef = block*0;
        for k = 0:7
            for l = 0:7
                coef(l+1, k+1) = sum(sum(DCT2D(k, l, N).*block));
            end
        end
        res(iy*8 +r, ix*8 +r) = coef;
    end
end

figure; imagesc(res(1:40, 1:40)); colorbar; axis image;
title('Coefficients of the first 5x5 blocks');


figure(6);
figure(7);

% Removal of coefficients

values = sort(res(:).^2, 'descend');
cumulative = cumsum(values);
cumulative = cumulative/cumulative(end)*100;

% Resynthesis

thresholds = [100 90 70 50];

for idx = 1:length(thresholds)
    threshold = thresholds(idx);

    if threshold == 100
        mask = true(size(res));
        thresholdValue = 0;
    else
        thresholdIndex = find(cumulative >= threshold, 1);
        thresholdValue = sqrt(values(thresholdIndex));
        mask = abs(res) >= thresholdValue;
    end

    keptRes = res.*mask;

    zeroed = 100*sum(~mask(:))/numel(res);
    removedEnergy = 100*sum(res(~mask).^2)/sum(res(:).^2);
    fprintf('%d %% energy: threshold %.2f, zeroed coef. %.2f %%, removed energy %.2f %%\n', ...
        threshold, thresholdValue, zeroed, removedEnergy);

    % Resynthesis keptRes -> newI

    newI = I*0;
    for iy = 0:by-1
        for ix = 0:bx-1
            coef = keptRes(iy*8 +r, ix*8 +r);
            block = ones(8)*128;
            for k = 0:7
                for l = 0:7
                    block = block + DCT2D(k, l, N)*coef(l+1, k+1);
                end
            end
            newI(iy*8 +r, ix*8 +r) = block;
        end
    end

    if threshold < 100
        figure(6);
        subplot(1, 3, idx - 1);
        imshow(mask);
        title(sprintf('%d %% energy', threshold));
    end

    figure(7);
    subplot(1, 4, idx);
    imshow(uint8(newI));
    title(sprintf('%d %% energy', threshold));
end
