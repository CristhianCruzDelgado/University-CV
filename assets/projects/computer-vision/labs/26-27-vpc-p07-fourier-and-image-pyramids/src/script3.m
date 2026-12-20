% Goal 3: Gaussian and Laplacian pyramids

a = im2double(imread('cameraman.tif'));
L = 4;
gaussianPyramid = cell(1,L);
laplacianPyramid = cell(1,L);

gaussianPyramid{1} = a;
for l = 1:L-1
    [gaussianPyramid{l+1}, laplacianPyramid{l}] = pyrdown(gaussianPyramid{l});
end
laplacianPyramid{L} = gaussianPyramid{L};

figure;
for l = 1:L
    subplot(2,L,l); imshow(gaussianPyramid{l});
    title(sprintf('Gaussian %dx%d', size(gaussianPyramid{l})));
    subplot(2,L,L+l); imshow(laplacianPyramid{l}, []);
    title(sprintf('Laplacian %dx%d', size(laplacianPyramid{l})));
end

% Resynthesis from the Laplacian pyramid
rec = laplacianPyramid{L};
for l = L-1:-1:1
    rec = pyrup(rec, laplacianPyramid{l});
end

% Attempt of resynthesis with only the Gaussian one, without residues
withoutResidues = gaussianPyramid{L};
for l = L-1:-1:1
    withoutResidues = pyrup(withoutResidues, zeros(size(gaussianPyramid{l})));
end

figure;
subplot(1,3,1); imshow(a); title('Original');
subplot(1,3,2); imshow(withoutResidues); title('Gaussian');
subplot(1,3,3); imshow(rec); title('Laplacian');
