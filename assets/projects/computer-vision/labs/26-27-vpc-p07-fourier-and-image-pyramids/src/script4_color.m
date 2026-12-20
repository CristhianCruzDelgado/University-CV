% Goal 4: image blending in color, channel by channel
f = im2double(imread("apple.png"));
g = im2double(imread("orange.png"));
m = im2double(imread("mask-diagonal.png"));
if size(m,3) == 3
    m = rgb2gray(m);
end
m = m / max(m(:));   % mask between 0 and 1

% Gaussian pyramid of the mask, the same for the three channels
m1 = pyrdown(m);
m2 = pyrdown(m1);
m3 = pyrdown(m2);
m4 = pyrdown(m3);

i = zeros(size(f));
directBlend = zeros(size(f));

for c = 1:3
    fc = f(:,:,c);
    gc = g(:,:,c);
    [f1, resf1] = pyrdown(fc);
    [f2, resf2] = pyrdown(f1);
    [f3, resf3] = pyrdown(f2);
    [f4, resf4] = pyrdown(f3);
    [g1, resg1] = pyrdown(gc);
    [g2, resg2] = pyrdown(g1);
    [g3, resg3] = pyrdown(g2);
    [g4, resg4] = pyrdown(g3);
    r4 = resf4 .* m3 + resg4 .* (1 - m3);
    r3 = resf3 .* m2 + resg3 .* (1 - m2);
    r2 = resf2 .* m1 + resg2 .* (1 - m1);
    r1 = resf1 .* m + resg1 .* (1 - m);
    i4 = f4 .* m4 + g4 .* (1 - m4);
    i3 = pyrup(i4, r4);
    i2 = pyrup(i3, r3);
    i1 = pyrup(i2, r2);
    i(:,:,c) = pyrup(i1, r1);
    directBlend(:,:,c) = fc .* m + gc .* (1 - m);
end

% Figure 1: originals and mask
figure;
subplot(1,3,1); imshow(f); title('Apple');
subplot(1,3,2); imshow(g); title('Orange');
subplot(1,3,3); imshow(m); title('Mask');

% Figure 2: direct blend against blend with pyramids
figure;
subplot(1,2,1); imshow(directBlend); title('Direct blend');
subplot(1,2,2); imshow(i); title('Blend with pyramids');
