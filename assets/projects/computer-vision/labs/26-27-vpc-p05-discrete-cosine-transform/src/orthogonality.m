N = 8;
products = zeros(N);
for i = 0:N-1
    ci = DCT1D(i, N);
    for j = 0:N-1
        cj = DCT1D(j, N);
        products(i+1, j+1) = sum(ci .* cj);
    end
end

imagesc(products); axis image;
title('Dot product between bases');
