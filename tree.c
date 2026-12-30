#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct { uint32_t id; char name[24]; } Row;
typedef struct { uint32_t low, page; } Branch;
typedef struct { uint32_t count; Row rows[9]; } Leaf;
typedef struct { uint32_t count; Branch child[31]; uint32_t reserved; } Root;
_Static_assert(sizeof(Leaf) == 256 && sizeof(Root) == 256, "page size");

static void page(FILE *db, uint32_t id, void *data, int write) {
    if (fseek(db, (long)id * 256, SEEK_SET) ||
        (write ? fwrite(data, 256, 1, db) : fread(data, 256, 1, db)) != 1) {
        perror("page I/O");
        exit(2);
    }
}

static unsigned locate(const Root *root, uint32_t key) {
    unsigned i = 0;
    while (i+1 < root->count && root->child[i+1].low <= key) ++i;
    return i;
}

static int insert(FILE *db, Root *root, Row row) {
    unsigned i = locate(root, row.id);
    Leaf leaf;
    page(db, root->child[i].page, &leaf, 0);
    Row tmp[10];
    unsigned j = 0;
    while (j < leaf.count && leaf.rows[j].id < row.id) ++j;
    if (j < leaf.count && leaf.rows[j].id == row.id) return 0;
    memcpy(tmp, leaf.rows, j*sizeof(Row));
    tmp[j] = row;
    memcpy(tmp+j+1, leaf.rows+j, (leaf.count-j)*sizeof(Row));
    if (leaf.count == 9) {
        if (root->count == 31) return -1;
        Leaf right = {.count = 5};
        memcpy(right.rows, tmp+5, 5*sizeof(Row));
        leaf.count = 5;
        unsigned id = root->count + 1;
        memmove(&root->child[i+2], &root->child[i+1],
                (root->count-i-1)*sizeof(Branch));
        root->child[i+1] = (Branch){tmp[5].id, id};
        root->count++;
        page(db, id, &right, 1);
    } else {
        leaf.count++;
    }
    memcpy(leaf.rows, tmp, leaf.count*sizeof(Row));
    page(db, root->child[i].page, &leaf, 1);
    page(db, 0, root, 1);
    return 1;
}

static int find(FILE *db, const Root *root, uint32_t id, Row *out) {
    Leaf leaf;
    page(db, root->child[locate(root, id)].page, &leaf, 0);
    for (unsigned j=0; j<leaf.count; j++) {
        if (leaf.rows[j].id == id) {
            *out = leaf.rows[j];
            return 1;
        }
    }
    return 0;
}

#define CHECK(x) do { if (!(x)) { fprintf(stderr, "failed at %d\n", __LINE__); return 1; } } while(0)

int main(int argc, char **argv) {
    if (argc != 2) { fprintf(stderr, "supply a new database path\n"); return 2; }
    FILE *db = fopen(argv[1], "wb+x");
    CHECK(db);
    Root root = {.count=1, .child={{0,1}}};
    Leaf empty = {0};
    page(db, 0, &root, 1);
    page(db, 1, &empty, 1);
    for (unsigned i=0; i<67; ++i) {
        Row row = {.id=(i*19)%67};
        snprintf(row.name, sizeof row.name, "item-%u", row.id);
        CHECK(insert(db, &root, row)==1);
        if (i==9) CHECK(root.count==2);
    }
    CHECK(insert(db, &root, (Row){.id=7})==0);
    CHECK(fclose(db)==0);
    db = fopen(argv[1], "rb");
    CHECK(db);
    page(db, 0, &root, 0);
    CHECK(root.count > 2);
    unsigned next=0;
    for (unsigned i=0; i<root.count; ++i) {
        Leaf leaf;
        page(db, root.child[i].page, &leaf, 0);
        CHECK(leaf.count>=5 && leaf.count<=9);
        for (unsigned j=0; j<leaf.count; j++) CHECK(leaf.rows[j].id==next++);
    }
    CHECK(next==67);
    Row got;
    for (unsigned i=0; i<67; i++) {
        char expected[24];
        snprintf(expected, sizeof expected, "item-%u", i);
        CHECK(find(db, &root, i, &got) && strcmp(got.name, expected)==0);
    }
    CHECK(!find(db, &root, 90, &got));
    printf("%u sorted rows across %u leaves after reopen\n", next, root.count);
    return fclose(db)!=0;
}
