% statistics.pl
% Prolog program that computes the mean, mode, median and standard deviation

:- use_module(library(lists)).
:- use_module(library(apply)).
:- use_module(library(readutil)).

mean(List, Mean) :-
    sumlist(List, Sum),
    length(List, N),
    N > 0,
    Mean is Sum / N.

mode(List, Modes) :-
    msort(List, Sorted),
    pack(Sorted, Packs),
    maplist(length, Packs, Freqs),
    max_list(Freqs, MaxFreq),
    findall(X, (member(P, Packs), length(P, MaxFreq), P = [X|_]), Modes).

pack([], []).
pack([X|Xs], [[X|Ys]|Zs]) :-
    transfer(X, Xs, Ys, Rest),
    pack(Rest, Zs).

transfer(X, [], [], []).
transfer(X, [Y|Ys], [Y|Zs], Rest) :- X == Y, !, transfer(X, Ys, Zs, Rest).
transfer(X, Ys, [], Ys).

median(List, Median) :-
    msort(List, Sorted),
    length(Sorted, N),
    (   N mod 2 =:= 1
    ->  I is N // 2,
        nth0(I, Sorted, Median)
    ;   I1 is N // 2 - 1,
        I2 is N // 2,
        nth0(I1, Sorted, V1),
        nth0(I2, Sorted, V2),
        Median is (V1 + V2) / 2
    ).

standard_deviation(List, Dev) :-
    mean(List, Mean),
    length(List, N),
    maplist({Mean}/[X,DX]>>(DX is (X - Mean) * (X - Mean)), List, Deltas),
    sumlist(Deltas, Sum),
    Var is Sum / N,
    Dev is sqrt(Var).

read_list(List) :-
    write('Enter the values as a list (for example: [1,2,3,4]): '),
    read_line_to_codes(user_input, Codes),
    atom_codes(Atom, Codes),
    atom_to_term(Atom, List, _).

print_list([]).
print_list([X]) :- write(X), nl.
print_list([X|Xs]) :- write(X), write(' '), print_list(Xs).

main :-
    read_list(List),
    mean(List, Mean),
    mode(List, Modes),
    median(List, Median),
    standard_deviation(List, Dev),
    write('Mean: '), write(Mean), nl,
    write('Mode: '), print_list(Modes),
    write('Median: '), write(Median), nl,
    write('Standard deviation: '), write(Dev), nl.

:- initialization(main, main).
