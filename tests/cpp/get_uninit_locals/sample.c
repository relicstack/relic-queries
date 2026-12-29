struct Pair { int left, right; };
void fill(int *out);

int maybe(int flag) {
    int n;
    if (flag) n = 1;
    return n;
}
int ready(void) {
    int x, y;
    static int z;
    x = 1;
    fill(&y);
    return x + y + z;
}
int partial(void) {
    struct Pair p;
    int a[2];
    p.left = 1;
    a[0] = 2;
    return p.right + a[1];
}
int early(void) {
    int x;
    int first = x;
    x = 5;
    return first;
}
int unused(void) {
    int n;
    return sizeof(n + 1);
}

struct Group { struct Pair first, second; };
void clear(void *);

int sibling(void) {
    struct Group group;
    group.first.left = 1;
    return group.second.left;
}
int whole(struct Pair value) {
    struct Group group;
    group.first = value;
    return group.first.left;
}
int by_address(void) {
    struct Group group;
    clear((&group.first));
    return group.first.left;
}
int array_member(void) {
    struct Pair array[2];
    array[0].left = 1;
    return array[1].left;
}
int multidimensional(void) {
    int cells[2][2];
    cells[0][1] = 3;
    return cells[1][1];
}
int initialized_array(void) {
    int cells[2][2];
    cells[0][1] = 3;
    return cells[0][1];
}
int assigned(void) {
    int value;
    (value) = 2;
    return value;
}
int cast_address(void) {
    int value;
    clear((void *)&value);
    return value;
}

int first_element(void) {
    int a[2];
    a[0] = 1;
    return *a;
}
int first_field(void) {
    struct Pair pairs[2];
    pairs->left = 1;
    return pairs[0].left;
}
int other_element(void) {
    struct Pair pairs[2];
    pairs[1].left = 1;
    return pairs->left;
}
int array_address(void) {
    int a[2];
    clear(&a);
    return *a;
}
int array_argument(void) {
    int a[2];
    fill(a);
    return *a;
}
int stacked(int k) {
    int x;
    switch (k) {
    case 1:
    case 2:
        (x = 2);
        return x;
    default:
        fill(&x);
        return x;
    }
}
int fallthrough(int k) {
    int x;
    switch (k) {
    case 1:
        k++;
        x = k;
    case 2:
        return x;
    }
    return 0;
}
int nested_switch(int k) {
    int x;
    x = 1;
    switch (k) {
    case 1:
        return x;
    }
    return 0;
}
int labelled(void) {
    int x;
start:
    x = 1;
    return x;
}
int skipped(int k) {
    int x;
    if (k) goto done;
    x = 1;
done:
    return x;
}
int later_jump(int k) {
    int x;
    x = 1;
    if (k) goto done;
    ++x;
done:
    return x;
}
int init(int *);
int discarded(void) {
    int x;
    (void)init(&x);
    return x;
}
int whole_element(struct Pair p) {
    struct Pair pairs[2];
    pairs[0] = p;
    return pairs->left;
}
int union_value(void) {
    union { unsigned u; int i; } v;
    v.u = 1;
    return v.i;
}
int union_partial(void) {
    union { unsigned char byte; int i; } v;
    v.byte = 1;
    return v.i;
}
int assigned_on_exit(int k) {
    int x;
    if (k) {
        x = 1;
        goto done;
    }
    x = 2;
done:
    return x;
}
int different_on_exit(int k) {
    struct Pair p;
    if (k) {
        p.right = 1;
        goto done;
    }
    p.left = 2;
done:
    return p.left;
}
void log_error(void);
int cleanup_on_exit(int k) {
    int x;
    if (k) {
        x = -1;
        log_error();
        goto done;
    }
    x = 0;
done:
    return x;
}
int inner_exit(int k) {
    int x;
    if (k) {
        x = -1;
        if (k > 1) goto done;
    }
    x = 0;
done:
    return x;
}
int jumped_cleanup(int k) {
    int x;
    if (k == 1) goto cleanup;
    if (k) {
        x = -1;
cleanup:
        log_error();
        goto done;
    }
    x = 0;
done:
    return x;
}
int case_cleanup(int k) {
    int x;
    switch (k) {
    case 1:
        x = -1;
    case 2:
        log_error();
        goto done;
    }
    x = 0;
done:
    return x;
}
