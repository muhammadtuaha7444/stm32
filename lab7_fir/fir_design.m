% FIR design with firls (professor's slide 19), taps saved as integers
pkg load signal
b = firls(128, [0 .26 .3 .6 .64 1], [0 0 1 1 0 0]);   % band-pass 0.3 .. 0.6
bq = round(b * 2^15);                                 % fixed point: scale by 2^15

fid = fopen('fir_coefs.h', 'w');
fprintf(fid, '#define NTAPS %d\n', length(bq));
fprintf(fid, '#define SHIFT 15\n');
fprintf(fid, 'int b[NTAPS] = {');
fprintf(fid, '%d,', bq);
fprintf(fid, '};\n');
fclose(fid);
printf('fir_coefs.h written: %d taps\n', length(bq));
