const start = get_time();
display(is_number(start));
display(start >= 0);
let now = start;
let spins = 0;
while (now - start < 20 && spins < 100000000) {
    now = get_time();
    spins = spins + 1;
}
display(now - start >= 20);
display(get_time() >= now);
