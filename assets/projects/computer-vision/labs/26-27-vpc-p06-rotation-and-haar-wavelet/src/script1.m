% First part

FACTOR = 4;

I = im2double(imread('cameraman.tif'));
[Ny, Nx] = size(I);
ISmoothed = interpolateHann(I, FACTOR);

figure('Name', 'Scaling by interpolation', 'Color', 'w');

subplot(1, 2, 1);
imshow(I, []);
title('Original image');

subplot(1, 2, 2);
imshow(ISmoothed, []);
title(sprintf('Filtered x%d', FACTOR));

% Second part

ANGLE = 30;
ANGLE_ON_SCREEN = -ANGLE;

theta = deg2rad(ANGLE_ON_SCREEN);
inverseTheta = -theta;
R = [cos(inverseTheta) -sin(inverseTheta);
    sin(inverseTheta)  cos(inverseTheta)];
[X, Y] = meshgrid(0:Nx-1, 0:Ny-1);
centerY = Ny / 2;
centerX = Nx / 2;
originalCoords = R * [X(:) - centerX, Y(:) - centerY]' * FACTOR;
XRot = reshape(originalCoords(1, :) + centerX * FACTOR, Ny, Nx);
YRot = reshape(originalCoords(2, :) + centerY * FACTOR, Ny, Nx);
IRotated = zeros(Ny, Nx);

for i = 1:Ny
    for j = 1:Nx
        yr = round(YRot(i, j));
        if yr >= 0 && yr < Ny * FACTOR
            xr = round(XRot(i, j));
            if xr >= 0 && xr < Nx * FACTOR
                IRotated(i, j) = ISmoothed(yr+1, xr+1);
            end
        end
    end
end

matlabRotation = imrotate(I, ANGLE, 'bilinear', 'crop');

figure('Name', 'Comparison with imrotate', 'Color', 'w');

subplot(1, 2, 1);
imshow(IRotated, []);
title('Rotation by the angle');

subplot(1, 2, 2);
imshow(matlabRotation, []);
title('MATLAB imrotate');

% Third part

points = zeros(Ny, Nx);
points(8:16:end, 8:16:end) = 1;
pointsX = interpolateHann(points, FACTOR);
readingMap = zeros(Ny * FACTOR, Nx * FACTOR);
rotatedPoints = zeros(Ny, Nx);

for i = 1:Ny
    for j = 1:Nx
        yr = round(YRot(i, j));
        xr = round(XRot(i, j));
        if yr >= 0 && yr < Ny * FACTOR && xr >= 0 && xr < Nx * FACTOR
            rotatedPoints(i, j) = pointsX(yr+1, xr+1);
            readingMap(yr+1, xr+1) = 1;
        end
    end
end

mapaLecturaVis = imdilate(readingMap, ones(3));
pointsXVis = pointsX / max(pointsX(:));
rotatedPointsVis = rotatedPoints / max(rotatedPoints(:));

figure('Name', 'Points and reading positions', 'Color', 'w');

subplot(1, 2, 1);
imshow(1 - pointsXVis, []);
title('Points');

subplot(1, 2, 2);
imshow(1 - rotatedPointsVis, []);
title('Rotated points');
