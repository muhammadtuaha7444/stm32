% IIR design with cheby1 (professor's slide 19), coefficients saved as integers
pkg load signal
[b, a] = cheby1(3, 1, [.3 .6]);        % band-pass 0.3 .. 0.6, 7 coefs b and 7 coefs a
printf('|poles| (float) : '); printf('%.4f ', abs(roots(a))); printf('\n');

S = 14;                                % fixed point: scale by 2^14 (a(3)=1.809 must fit)
bq = round(b * 2^S);
aq = round(a * 2^S);
printf('|poles| (integer): '); printf('%.4f ', abs(roots(aq))); printf('\n');
if max(abs(roots(aq))) >= 1
  printf('UNSTABLE after rounding: increase S\n');
end

fid = fopen('iir_coefs.h', 'w');
fprintf(fid, '#define NCOEF %d\n', length(bq));
fprintf(fid, '#define SHIFT %d\n', S);
fprintf(fid, 'int b[NCOEF] = {'); fprintf(fid, '%d,', bq); fprintf(fid, '};\n');
fprintf(fid, 'int a[NCOEF] = {'); fprintf(fid, '%d,', aq); fprintf(fid, '};\n');
fclose(fid);
printf('iir_coefs.h written: %d coefs b and a\n', length(bq));
