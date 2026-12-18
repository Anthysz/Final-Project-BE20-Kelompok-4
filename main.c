/* Food Festival Management System - Final Project Semester 1.
   Seluruh program ada di file ini. Data disimpan ke festival.txt.
   Konsep: struct, array, fungsi, perulangan, percabangan, dan file I/O. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <time.h>

/* 1. Struktur data dan array global. */
#define MAX_TENANTS 3
#define MAX_MENU 20
#define MAX_ORDERS 1000
#define MAX_STOCK 1000000
#define MAX_PRICE 100000000LL
#define DATE_SIZE 11
#define UI_WIDTH 74

struct Menu {
  int id;
  char nama[50];
  long long harga_jual;
  long long modal;
  int stok;
};

struct Tenant {
  char username[30];
  char password[30];
  char nama_toko[50];
  struct Menu daftar_menu[MAX_MENU];
  int jumlah_menu;
};

/* Harga dan modal disalin saat checkout agar riwayat tetap akurat. */
struct OrderItem {
  int menu_id;
  char nama_menu[50];
  int jumlah;
  long long harga_jual;
  long long modal;
};

#define CASH 1
#define TRANSFER 2
#define MENUNGGU 0
#define SELESAI 1

struct Order {
  int tenant_id;
  int nomor;
  int status;
  int pembayaran;
  char tanggal_dibuat[DATE_SIZE];
  char tanggal_selesai[DATE_SIZE];
  struct OrderItem items[MAX_MENU];
  int jumlah_item;
};

struct Tenant tenants[MAX_TENANTS] = {
  {
    "burgerbangz",  // usn
    "burger123",    // psw
    "Burger Bangz", // nama
    {
      // produk
      // id   nama            jual  modal  stok
      {1, "Cheese Burger", 25000, 15000, 45},
      {2, "Beef Burger", 30000, 18000, 20},
      {3, "French Fries", 15000, 8000, 50},
    },
    3,
  },
  {
    "kopisenja",
    "kopi123",
    "Kopi Senja",
    {
      {1, "Kopi Susu Senja", 18000, 8000, 60},
      {2, "Americano", 15000, 6000, 40},
      {3, "Chocolate Latte", 22000, 10000, 35},
    },
    3,
  },
  {
    "taichanmantap",
    "sate123",
    "Sate Taichan Mantap",
    {
      {1, "Sate Taichan 10 Tusuk", 25000, 14000, 50},
      {2, "Lontong", 5000, 2000, 70},
      {3, "Es Teh", 6000, 2000, 80},
    },
    3,
  },
};

int compare_nama_toko(void const *a, void const *b) {
  return strcmp(
      ((struct Tenant const *)a)->nama_toko, ((struct Tenant const *)b)->nama_toko);
}

int compare_id(void const *a, void const *b) {
  return ((struct Order const *)b)->nomor - ((struct Order const *)a)->nomor;
}

int compare_status(void const *a, void const *b) {
  struct Order const *order_a = (struct Order const *)a;
  struct Order const *order_b = (struct Order const *)b;
  if (order_a->status != order_b->status) {
    return order_a->status - order_b->status;
  }
  if (order_a->tenant_id != order_b->tenant_id) {
    return order_a->tenant_id - order_b->tenant_id;
  }
  if (order_a->nomor != order_b->nomor) {
    return order_a->nomor - order_b->nomor;
  }
  return 0;
}

int jumlah_tenant = MAX_TENANTS;
struct Order orders[MAX_ORDERS];
int jumlah_order = 0;
int input_ended = 0;

/* Tampilan ASCII agar tetap rapi pada terminal biasa. */
void clear_screen(void) {
  const char *terminal = getenv("TERM");

  if (terminal != NULL && strcmp(terminal, "dumb") != 0) {
    printf("\033[2J\033[H");
    fflush(stdout);
  }
}

void ui_line(char fill) {
  printf("  +");
  for (int i = 0; i < UI_WIDTH; i++) {
    putchar(fill);
  }
  puts("+");
}

void ui_row(const char text[]) {
  printf("  | %-72.72s |\n", text);
}

void ui_header(const char title[], const char subtitle[]) {
  clear_screen();
  putchar('\n');
  ui_line('=');
  ui_row("FOOD FESTIVAL                                BINUS UNIVERSITY / MALANG");
  ui_line('-');
  ui_row(title);
  ui_row(subtitle);
  ui_line('=');
  putchar('\n');
}

void ui_option(int number, const char label[], const char description[]) {
  char row[160];
  snprintf(row, sizeof row, "[%d] %-28.28s %s", number, label, description);
  ui_row(row);
}

/* 2. Fungsi pembantu untuk input dan perhitungan. */
int read_line(const char prompt[], char buffer[], int size) {
  if (input_ended) {
    return 0;
  }

  for (;;) {
    fputs(prompt, stdout);
    fflush(stdout);

    if (fgets(buffer, size, stdin) == NULL) {
      input_ended = 1;
      return 0;
    }

    int length = (int)strlen(buffer);
    if (length > 0 && buffer[length - 1] == '\n') {
      buffer[--length] = '\0';
      if (length > 0 && buffer[length - 1] == '\r') {
        buffer[--length] = '\0';
      }
      return 1;
    }

    int ch = getchar();
    if (ch == EOF) {
      input_ended = 1;
      return 0;
    }
    if (ch == '\n') {
      return 1;
    }
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
    puts("\n  [!] Input terlalu panjang. Silakan ulangi.");
    if (ch == EOF) {
      input_ended = 1;
      return 0;
    }
  }
}

int read_int(const char prompt[], int min, int max, int *result) {
  char line[128];

  while (read_line(prompt, line, sizeof line)) {
    int value;
    char extra;

    /* Maksimal 9 karakter angka; karakter tambahan membuat input ditolak. */
    if (sscanf(line, " %9d %c", &value, &extra) == 1 && value >= min && value <= max) {
      *result = value;
      return 1;
    }
    printf("\n  [!] Masukkan bilangan bulat antara %d dan %d.\n", min, max);
  }
  return 0;
}

int wait_for_continue(void) {
  char line[16];
  return read_line("\n  Tekan Enter untuk melanjutkan...", line, sizeof line);
}

int confirm(const char prompt[]) {
  char line[16];

  while (read_line(prompt, line, sizeof line)) {
    if (strcmp(line, "Y") == 0 || strcmp(line, "y") == 0) {
      return 1;
    }
    if (strcmp(line, "N") == 0 || strcmp(line, "n") == 0) {
      return 0;
    }
    puts("\n  [!] Masukkan Y atau N.");
  }
  return 0;
}

int read_password(char buffer[], int size) {
  return read_line("  Password: ", buffer, size);
}

int current_date(char result[DATE_SIZE]) {
  time_t now = time(NULL);
  struct tm *local = localtime(&now);
  return local != NULL && strftime(result, DATE_SIZE, "%Y-%m-%d", local) == 10;
}

int menu_index(int tenant_id, int menu_id) {
  struct Tenant tenant = tenants[tenant_id];

  for (int i = 0; i < tenant.jumlah_menu; i++) {
    if (tenant.daftar_menu[i].id == menu_id) {
      return i;
    }
  }
  return -1;
}

int reserved_stock(int tenant_id, int menu_id) {
  int reserved = 0;

  for (int i = 0; i < jumlah_order; i++) {
    struct Order order = orders[i];
    if (order.tenant_id != tenant_id || order.status != MENUNGGU) {
      continue;
    }
    for (int j = 0; j < order.jumlah_item; j++) {
      if (order.items[j].menu_id == menu_id) {
        reserved += order.items[j].jumlah;
      }
    }
  }
  return reserved;
}

long long order_total(struct Order order) {
  long long total = 0;

  for (int i = 0; i < order.jumlah_item; i++) {
    total += order.items[i].harga_jual * order.items[i].jumlah;
  }
  return total;
}

void queue_number(struct Order order, char buffer[], int size) {
  snprintf(buffer, size, "%c%03d", 'A' + order.tenant_id, order.nomor);
}

int valid_date(const char text[]) {
  if (strlen(text) != 10 || text[4] != '-' || text[7] != '-') {
    return 0;
  }
  for (int i = 0; i < 10; i++) {
    if (i != 4 && i != 7 && !isdigit((unsigned char)text[i])) {
      return 0;
    }
  }
  int year = (text[0] - '0') * 1000 + (text[1] - '0') * 100 + (text[2] - '0') * 10 +
      text[3] - '0';
  int month = (text[5] - '0') * 10 + text[6] - '0';
  int day = (text[8] - '0') * 10 + text[9] - '0';
  const int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
  if (year < 1 || month < 1 || month > 12) {
    return 0;
  }
  int limit = days[month - 1];
  if (month == 2 && year % 4 == 0 && (year % 100 != 0 || year % 400 == 0)) {
    limit++;
  }
  return day >= 1 && day <= limit;
}

/* 3. Baca dan tulis semua data menggunakan file teks. */
int storage_save(void) {
  FILE *file = fopen("festival.txt.tmp", "w");

  if (file == NULL) {
    puts("Gagal membuka file. Perubahan dibatalkan.");
    return 0;
  }

  fprintf(file, "FFMS|1\nTENANTS|%d\n", jumlah_tenant);
  for (int i = 0; i < jumlah_tenant; i++) {
    struct Tenant tenant = tenants[i];
    fprintf(file, "TENANT|%s|%s|%s|%d\n", tenant.username, tenant.password,
        tenant.nama_toko, tenant.jumlah_menu);
    for (int j = 0; j < tenant.jumlah_menu; j++) {
      struct Menu menu = tenant.daftar_menu[j];
      fprintf(file, "MENU|%d|%s|%lld|%lld|%d\n", menu.id, menu.nama, menu.harga_jual,
          menu.modal, menu.stok);
    }
  }
  fprintf(file, "ORDERS|%d\n", jumlah_order);
  struct Order sorted_orders[MAX_ORDERS];
  memcpy(sorted_orders, orders, sizeof(struct Order) * jumlah_order);
  qsort(sorted_orders, jumlah_order, sizeof(struct Order), compare_status);
  for (int i = 0; i < jumlah_order; i++) {
    struct Order order = sorted_orders[i];
    fprintf(file, "ORDER|%d|%d|%d|%d|%s|%s|%d\n", order.tenant_id, order.nomor,
        order.status, order.pembayaran, order.tanggal_dibuat, order.tanggal_selesai,
        order.jumlah_item);
    for (int j = 0; j < order.jumlah_item; j++) {
      struct OrderItem item = order.items[j];
      fprintf(file, "ITEM|%d|%s|%lld|%lld|%d\n", item.menu_id, item.nama_menu,
          item.harga_jual, item.modal, item.jumlah);
    }
  }
  fprintf(file, "END\n");
  int berhasil = !ferror(file);
  if (fclose(file) != 0) {
    berhasil = 0;
  }
  if (berhasil && rename("festival.txt.tmp", "festival.txt") != 0) {
    berhasil = 0;
  }
  if (!berhasil) {
    remove("festival.txt.tmp");
    puts("Data gagal disimpan. Perubahan dibatalkan.");
  }
  return berhasil;
}

int file_line(FILE *file, char line[]) {
  if (fgets(line, 512, file) == NULL) {
    return 0;
  }
  int length = (int)strlen(line);
  if (length == 0 || line[length - 1] != '\n') {
    return 0;
  }
  line[--length] = '\0';
  if (length > 0 && line[length - 1] == '\r') {
    line[--length] = '\0';
  }
  return length > 0;
}

int valid_text(char text[]) {
  for (int i = 0; text[i] != '\0'; i++) {
    if (iscntrl((unsigned char)text[i])) {
      return 0;
    }
  }
  return text[0] != '\0';
}

int load_data(FILE *file) {
  char line[512];
  int used, count;

  if (!file_line(file, line) || strcmp(line, "FFMS|1") != 0) {
    return 0;
  }
  if (!file_line(file, line) || sscanf(line, "TENANTS|%1d%n", &count, &used) != 1 ||
      line[used] != '\0' || count != MAX_TENANTS) {
    return 0;
  }

  /* Angka pada format sscanf membatasi panjang input supaya aman.
     %n mencatat posisi akhir; sisa karakter berarti baris tidak valid. */
  for (int i = 0; i < jumlah_tenant; i++) {
    struct Tenant tenant = {0};
    if (!file_line(file, line) ||
        sscanf(line, "TENANT|%29[^|]|%29[^|]|%49[^|]|%2d%n", tenant.username,
            tenant.password, tenant.nama_toko, &tenant.jumlah_menu, &used) != 4 ||
        line[used] != '\0' || tenant.jumlah_menu < 1 || tenant.jumlah_menu > MAX_MENU ||
        !valid_text(tenant.username) || !valid_text(tenant.password) ||
        !valid_text(tenant.nama_toko)) {
      return 0;
    }
    for (int j = 0; j < i; j++) {
      if (strcmp(tenant.username, tenants[j].username) == 0) {
        return 0;
      }
    }
    for (int j = 0; j < tenant.jumlah_menu; j++) {
      struct Menu menu;
      if (!file_line(file, line) ||
          sscanf(line, "MENU|%2d|%49[^|]|%9lld|%9lld|%7d%n", &menu.id, menu.nama,
              &menu.harga_jual, &menu.modal, &menu.stok, &used) != 5 ||
          line[used] != '\0' || menu.id < 1 || menu.id > MAX_MENU ||
          !valid_text(menu.nama) || menu.harga_jual < 1 ||
          menu.harga_jual > MAX_PRICE || menu.modal < 0 ||
          menu.modal > menu.harga_jual || menu.stok < 0 || menu.stok > MAX_STOCK) {
        return 0;
      }
      for (int k = 0; k < j; k++) {
        if (tenant.daftar_menu[k].id == menu.id) {
          return 0;
        }
      }
      tenant.daftar_menu[j] = menu;
    }
    tenants[i] = tenant;
  }
  if (!file_line(file, line) ||
      sscanf(line, "ORDERS|%4d%n", &jumlah_order, &used) != 1 || line[used] != '\0' ||
      jumlah_order < 0 || jumlah_order > MAX_ORDERS) {
    return 0;
  }

  for (int i = 0; i < jumlah_order; i++) {
    struct Order order = {0};
    if (!file_line(file, line) ||
        sscanf(line, "ORDER|%1d|%4d|%1d|%1d|%10[^|]|%10[^|]|%2d%n", &order.tenant_id,
            &order.nomor, &order.status, &order.pembayaran, order.tanggal_dibuat,
            order.tanggal_selesai, &order.jumlah_item, &used) != 7 ||
        line[used] != '\0' || order.tenant_id < 0 || order.tenant_id >= jumlah_tenant ||
        order.nomor < 1 || order.nomor > 9999 || order.status < MENUNGGU ||
        order.status > SELESAI || order.pembayaran < CASH ||
        order.pembayaran > TRANSFER || !valid_date(order.tanggal_dibuat) ||
        order.jumlah_item < 1 || order.jumlah_item > MAX_MENU) {
      return 0;
    }
    if (order.status == MENUNGGU) {
      if (strcmp(order.tanggal_selesai, "-") != 0) {
        return 0;
      }
    } else if (!valid_date(order.tanggal_selesai)) {
      return 0;
    }

    for (int j = 0; j < order.jumlah_item; j++) {
      struct OrderItem item;
      if (!file_line(file, line) ||
          sscanf(line, "ITEM|%2d|%49[^|]|%9lld|%9lld|%7d%n", &item.menu_id,
              item.nama_menu, &item.harga_jual, &item.modal, &item.jumlah,
              &used) != 5 ||
          line[used] != '\0' || menu_index(order.tenant_id, item.menu_id) < 0 ||
          !valid_text(item.nama_menu) || item.harga_jual < 1 ||
          item.harga_jual > MAX_PRICE || item.modal < 0 ||
          item.modal > item.harga_jual || item.jumlah < 1 || item.jumlah > MAX_STOCK) {
        return 0;
      }
      for (int k = 0; k < j; k++) {
        if (order.items[k].menu_id == item.menu_id) {
          return 0;
        }
      }
      order.items[j] = item;
    }
    orders[i] = order;
  }

  struct Order original_orders[MAX_ORDERS];
  memcpy(original_orders, orders, sizeof(struct Order) * jumlah_order);
  for (int i = 0; i < jumlah_order; i++) {
    for (int k = 0; k < i; k++) {
      if (original_orders[k].tenant_id == orders[i].tenant_id &&
          original_orders[k].nomor == original_orders[i].nomor) {
        int candidate = 1;
        while (candidate < 10000) {
          int in_use = 0;
          for (int j = 0; j < jumlah_order; j++) {
            if (original_orders[j].tenant_id == orders[i].tenant_id &&
                original_orders[j].nomor == candidate) {
              in_use = 1;
              break;
            }
          }
          if (!in_use) {
            for (int j = 0; j < i; j++) {
              if (orders[j].tenant_id == orders[i].tenant_id &&
                  orders[j].nomor == candidate) {
                in_use = 1;
                break;
              }
            }
          }
          if (!in_use) {
            orders[i].nomor = candidate;
            break;
          }
          candidate++;
        }
        break;
      }
    }
  }

  if (!file_line(file, line) || strcmp(line, "END") != 0) {
    return 0;
  }
  int ch;
  while ((ch = fgetc(file)) != EOF) {
    if (!isspace((unsigned char)ch)) {
      return 0;
    }
  }
  if (ferror(file)) {
    return 0;
  }
  for (int i = 0; i < jumlah_tenant; i++) {
    for (int j = 0; j < tenants[i].jumlah_menu; j++) {
      struct Menu menu = tenants[i].daftar_menu[j];
      if (reserved_stock(i, menu.id) > menu.stok) {
        return 0;
      }
    }
  }
  return 1;
}

int storage_init(void) {
  FILE *file = fopen("festival.txt", "r");
  if (file == NULL) {
    if (errno == ENOENT) {
      return storage_save();
    }
    puts("File data tidak dapat dibaca.");
    return 0;
  }
  int berhasil = load_data(file);
  if (fclose(file) != 0) {
    berhasil = 0;
  }
  if (!berhasil) {
    puts("Data festival rusak. File asli tidak diubah.");
  }
  return berhasil;
}

void rupiah(long long amount, char buffer[], int size) {
  char digits[32], formatted[48];
  snprintf(digits, sizeof digits, "%lld", amount);
  int length = (int)strlen(digits), position = 0;
  for (int i = 0; i < length; i++) {
    formatted[position++] = digits[i];
    if ((length - i - 1) % 3 == 0 && i + 1 < length) {
      formatted[position++] = '.';
    }
  }
  formatted[position] = '\0';
  snprintf(buffer, size, "Rp %s", formatted);
}

void ui_amount(const char label[], long long amount) {
  char price[64], row[160];
  rupiah(amount, price, sizeof price);
  snprintf(row, sizeof row, "%-40.40s %30s", label, price);
  ui_row(row);
}

int available_stock(int tenant_id, int menu_id) {
  int index = menu_index(tenant_id, menu_id);
  return tenants[tenant_id].daftar_menu[index].stok -
      reserved_stock(tenant_id, menu_id);
}

void show_menu(int tenant_id, int inventory) {
  struct Tenant tenant = tenants[tenant_id];
  char row[160], price[64], stock[16];

  ui_header(inventory ? "INVENTARIS TENANT" : "KATALOG MENU", tenant.nama_toko);
  ui_line('-');

  if (inventory) {
    snprintf(row, sizeof row, "%-3s %-24s %8s %8s %8s %14s", "ID", "MENU", "FISIK",
        "DIPESAN", "TERSEDIA", "HARGA");
  } else {
    snprintf(row, sizeof row, "%-3s %-33s %18s %12s", "ID", "MENU", "HARGA / PORSI",
        "TERSEDIA");
  }
  ui_row(row);
  ui_line('-');

  for (int i = 0; i < tenant.jumlah_menu; i++) {
    struct Menu menu = tenant.daftar_menu[i];
    int reserved = reserved_stock(tenant_id, menu.id);
    int available = menu.stok - reserved;
    rupiah(menu.harga_jual, price, sizeof price);

    if (inventory) {
      snprintf(row, sizeof row, "%-3d %-24.24s %8d %8d %8d %14s", menu.id, menu.nama,
          menu.stok, reserved, available, price);
    } else {
      if (available == 0) {
        strcpy(stock, "HABIS");
      } else {
        snprintf(stock, sizeof stock, "%d", available);
      }
      snprintf(
          row, sizeof row, "%-3d %-33.33s %18s %12s", menu.id, menu.nama, price, stock);
    }
    ui_row(row);
  }

  ui_line('-');
  if (inventory) {
    ui_row("Tersedia = stok fisik - porsi yang dicadangkan untuk pesanan.");
  } else {
    ui_row("Harga dalam rupiah. Pilih menu melalui ID pada kolom pertama.");
  }
  ui_line('-');
}

long long show_cart(int tenant_id, const int quantities[MAX_MENU]) {
  struct Tenant tenant = tenants[tenant_id];
  long long total = 0;
  char row[160], price[64];

  ui_header("KERANJANG BELANJA", tenant.nama_toko);
  ui_line('-');
  snprintf(row, sizeof row, "%-3s %-32s %10s %23s", "ID", "MENU", "PORSI", "SUBTOTAL");
  ui_row(row);
  ui_line('-');

  for (int i = 0; i < tenant.jumlah_menu; i++) {
    if (quantities[i] == 0) {
      continue;
    }
    struct Menu menu = tenant.daftar_menu[i];
    long long subtotal = menu.harga_jual * quantities[i];
    rupiah(subtotal, price, sizeof price);
    snprintf(row, sizeof row, "%-3d %-32.32s %10d %23s", menu.id, menu.nama,
        quantities[i], price);
    ui_row(row);
    total += subtotal;
  }

  if (total == 0) {
    ui_row("Keranjang masih kosong.");
    ui_row("Pilih Tambah item untuk mulai memesan.");
  }
  ui_line('-');
  ui_amount("TOTAL PESANAN", total);
  ui_line('=');
  return total;
}

void show_order(struct Order order) {
  char queue[16], price[64], row[160];
  queue_number(order, queue, sizeof queue);

  ui_line('-');
  snprintf(row, sizeof row, "#%s  |  %s  |  %s", queue,
      order.status == MENUNGGU ? "MENUNGGU" : "SELESAI",
      order.pembayaran == CASH ? "CASH" : "TRANSFER");
  ui_row(row);
  snprintf(row, sizeof row, "Tanggal pesanan: %s", order.tanggal_dibuat);
  ui_row(row);
  ui_line('-');

  for (int i = 0; i < order.jumlah_item; i++) {
    struct OrderItem item = order.items[i];
    rupiah(item.harga_jual * item.jumlah, price, sizeof price);
    snprintf(
        row, sizeof row, "%7dx  %-32.32s %29s", item.jumlah, item.nama_menu, price);
    ui_row(row);
  }

  ui_line('-');
  ui_amount("Total", order_total(order));
  if (order.status == SELESAI) {
    snprintf(row, sizeof row, "Diselesaikan pada %s", order.tanggal_selesai);
    ui_row(row);
  }
  ui_line('-');
  putchar('\n');
}

int checkout(int tenant_id, const int quantities[MAX_MENU]) {
  if (show_cart(tenant_id, quantities) == 0) {
    return 0;
  }
  if (jumlah_order >= MAX_ORDERS) {
    puts("Kapasitas riwayat pesanan penuh. Checkout tidak dapat dilakukan.");
    return 0;
  }
  struct Order order = {0};
  order.tenant_id = tenant_id;
  order.nomor = 1;
  order.status = MENUNGGU;
  strcpy(order.tanggal_selesai, "-");
  if (!current_date(order.tanggal_dibuat)) {
    puts("Tanggal sistem tidak tersedia. Checkout dibatalkan.");
    return 0;
  }
  for (int i = 0; i < jumlah_order; i++) {
    if (orders[i].tenant_id == tenant_id && orders[i].nomor >= order.nomor) {
      order.nomor = orders[i].nomor + 1;
    }
  }
  struct Tenant tenant = tenants[tenant_id];
  for (int i = 0; i < tenant.jumlah_menu; i++) {
    if (quantities[i] == 0) {
      continue;
    }
    struct Menu menu = tenant.daftar_menu[i];
    if (quantities[i] > available_stock(tenant_id, menu.id)) {
      puts("Stok tidak mencukupi. Silakan ubah keranjang.");
      return 0;
    }
    struct OrderItem item;
    item.menu_id = menu.id;
    strcpy(item.nama_menu, menu.nama);
    item.jumlah = quantities[i];
    item.harga_jual = menu.harga_jual;
    item.modal = menu.modal;
    order.items[order.jumlah_item++] = item;
  }
  putchar('\n');
  ui_line('-');
  ui_row("METODE PEMBAYARAN");
  ui_line('-');
  ui_option(1, "Cash", "Konfirmasi pembayaran tunai");
  ui_option(2, "Transfer", "Konfirmasi pembayaran transfer");
  ui_option(0, "Kembali", "Lanjutkan mengatur keranjang");
  ui_line('-');
  if (!read_int("  > Pilih metode: ", 0, 2, &order.pembayaran) ||
      order.pembayaran == 0) {
    return 0;
  }
  if (!confirm(order.pembayaran == CASH ? "  > Pembayaran tunai sudah diterima? (Y/N): "
                                        : "  > Transfer sudah dikonfirmasi? (Y/N): ")) {
    puts("Checkout dibatalkan. Keranjang tetap tersedia.");
    return 0;
  }
  orders[jumlah_order++] = order;
  if (!storage_save()) {
    jumlah_order--;
    return 0;
  }
  ui_header("PEMBAYARAN BERHASIL", tenant.nama_toko);
  ui_line('=');
  ui_row("STRUK PEMBAYARAN  /  LUNAS");
  ui_line('=');
  show_order(order);
  ui_line('-');
  ui_row("Simpan nomor antrean di atas untuk mengambil pesanan Anda.");
  ui_row("Stok dicadangkan. Silakan tunggu sampai pesanan selesai.");
  ui_line('-');
  return 1;
}

/* 4. Menu pembeli: keranjang dan checkout. */
void shop(int tenant_id) {
  int quantities[MAX_MENU] = {0};
  struct Tenant tenant = tenants[tenant_id];

  while (!input_ended) {
    show_menu(tenant_id, 0);

    long long total = 0;
    int portions = 0;
    char row[160], price[64];
    for (int i = 0; i < tenant.jumlah_menu; i++) {
      portions += quantities[i];
      total += quantities[i] * tenant.daftar_menu[i].harga_jual;
    }
    rupiah(total, price, sizeof price);
    snprintf(row, sizeof row, "KERANJANG: %d porsi  |  %s", portions, price);

    putchar('\n');
    ui_line('-');
    ui_row(row);
    ui_line('-');
    ui_option(1, "Tambah item", "Pilih menu dan jumlah porsi");
    ui_option(2, "Lihat keranjang", "Periksa rincian pesanan");
    ui_option(3, "Ubah / hapus item", "Atur jumlah porsi");
    ui_option(4, "Checkout", "Pilih metode pembayaran");
    ui_line('-');
    ui_option(0, "Kembali", "Batalkan keranjang ini");
    ui_line('-');

    int choice;
    if (!read_int("\n  > Pilih tindakan: ", 0, 4, &choice)) {
      return;
    }

    if (choice == 0) {
      if (portions == 0 || confirm("\n  > Batalkan keranjang? (Y/N): ")) {
        return;
      }
    } else if (choice == 2) {
      show_cart(tenant_id, quantities);
      wait_for_continue();
    } else if (choice == 4) {
      int purchased = checkout(tenant_id, quantities);
      wait_for_continue();
      if (purchased) {
        return;
      }
    } else {
      int id, quantity;
      if (choice == 3) {
        show_cart(tenant_id, quantities);
        puts("\n  Masukkan jumlah baru, atau 0 untuk menghapus item.");
      }
      if (!read_int("\n  > ID menu (0 kembali): ", 0, MAX_MENU, &id)) {
        return;
      }
      if (id == 0) {
        continue;
      }

      int index = menu_index(tenant_id, id);
      if (index < 0) {
        puts("\n  [!] ID menu tidak ditemukan.");
        wait_for_continue();
        continue;
      }
      if (choice == 3 && quantities[index] == 0) {
        puts("\n  [!] Menu tersebut belum ada di keranjang.");
        wait_for_continue();
        continue;
      }

      int limit = available_stock(tenant_id, id);
      if (choice == 1) {
        limit -= quantities[index];
      }
      if (choice == 1 && limit <= 0) {
        puts("\n  [!] Stok habis atau seluruhnya sudah ada di keranjang.");
        wait_for_continue();
        continue;
      }

      printf("\n  Menu: %s\n  Jumlah maksimum: %d porsi\n",
          tenant.daftar_menu[index].nama, limit);
      if (!read_int(choice == 1 ? "  > Tambah porsi (0 batal): "
                                : "  > Jumlah baru (0 hapus): ",
              0, limit, &quantity)) {
        return;
      }
      if (choice == 1) {
        quantities[index] += quantity;
      } else {
        quantities[index] = quantity;
      }

      show_cart(tenant_id, quantities);
      puts("\n  [OK] Keranjang diperbarui.");
      wait_for_continue();
    }
  }
}

void buyer(void) {
  while (!input_ended) {
    ui_header("JELAJAHI TENANT", "Pilih tempat makan, lalu susun pesanan Anda.");
    ui_line('-');

    for (int i = 0; i < jumlah_tenant; i++) {
      char row[160];
      int portions = 0, available_menus = 0;
      for (int j = 0; j < tenants[i].jumlah_menu; j++) {
        int stock = available_stock(i, tenants[i].daftar_menu[j].id);
        portions += stock;
        if (stock > 0) {
          available_menus++;
        }
      }
      snprintf(row, sizeof row, "[%d] %s", i + 1, tenants[i].nama_toko);
      ui_row(row);
      snprintf(row, sizeof row, "    %d menu tersedia  /  %d porsi", available_menus,
          portions);
      ui_row(row);
      ui_line('-');
    }

    ui_option(0, "Menu utama", "Kembali memilih peran");
    ui_line('-');
    int choice;
    if (!read_int("\n  > Pilih tenant: ", 0, jumlah_tenant, &choice) || choice == 0) {
      return;
    }
    shop(choice - 1);
  }
}

/* 5. Menu tenant: antrean, stok, laporan, dan login. */
void process_queue(int tenant_id) {
  int oldest = -1;
  ui_header("ANTREAN PESANAN", tenants[tenant_id].nama_toko);
  puts("  Pesanan diproses dari nomor antrean paling awal.\n");
  for (int i = 0; i < jumlah_order; i++) {
    struct Order order = orders[i];
    if (order.tenant_id == tenant_id && order.status == MENUNGGU) {
      if (oldest < 0) {
        oldest = i;
      }
      show_order(order);
    }
  }
  if (oldest < 0) {
    ui_line('-');
    ui_row("Belum ada pesanan menunggu.");
    ui_row("Pesanan baru akan tampil setelah pembeli checkout.");
    ui_line('-');
    return;
  }
  struct Order order = orders[oldest];
  char queue[16], prompt[96], date[DATE_SIZE];
  queue_number(order, queue, sizeof queue);
  snprintf(
      prompt, sizeof prompt, "  > Selesaikan antrean terdepan #%s? (Y/N): ", queue);
  if (!confirm(prompt)) {
    return;
  }
  if (!current_date(date)) {
    puts("Tanggal sistem tidak tersedia. Pesanan belum diubah.");
    return;
  }
  for (int i = 0; i < order.jumlah_item; i++) {
    int index = menu_index(tenant_id, order.items[i].menu_id);
    if (index < 0 ||
        tenants[tenant_id].daftar_menu[index].stok < order.items[i].jumlah) {
      puts("Stok tidak konsisten. Pesanan belum diubah.");
      return;
    }
  }
  for (int i = 0; i < order.jumlah_item; i++) {
    int index = menu_index(tenant_id, order.items[i].menu_id);
    tenants[tenant_id].daftar_menu[index].stok -= order.items[i].jumlah;
  }
  order.status = SELESAI;
  strcpy(order.tanggal_selesai, date);
  orders[oldest] = order;
  if (!storage_save()) {
    order.status = MENUNGGU;
    strcpy(order.tanggal_selesai, "-");
    orders[oldest] = order;
    for (int i = 0; i < order.jumlah_item; i++) {
      int index = menu_index(tenant_id, order.items[i].menu_id);
      tenants[tenant_id].daftar_menu[index].stok += order.items[i].jumlah;
    }
    return;
  }
  printf("Antrean #%s selesai diproses. Stok dan laporan diperbarui.\n", queue);
}

void report(int tenant_id) {
  char today[DATE_SIZE], subtitle[128], row[160];
  if (!current_date(today)) {
    puts("\n  [!] Tanggal sistem tidak tersedia.");
    return;
  }
  snprintf(subtitle, sizeof subtitle, "%s  /  %s", tenants[tenant_id].nama_toko, today);
  ui_header("LAPORAN KEUANGAN HARIAN", subtitle);

  long long revenue = 0, cost = 0, cash = 0, transfer = 0, portions = 0;
  int completed = 0, pending = 0;
  for (int i = 0; i < jumlah_order; i++) {
    struct Order order = orders[i];
    if (order.tenant_id != tenant_id) {
      continue;
    }
    if (order.status == MENUNGGU) {
      pending++;
      continue;
    }
    if (strcmp(order.tanggal_selesai, today) != 0) {
      continue;
    }
    completed++;
    long long total = order_total(order);
    revenue += total;
    if (order.pembayaran == CASH) {
      cash += total;
    } else {
      transfer += total;
    }
    for (int j = 0; j < order.jumlah_item; j++) {
      cost += order.items[j].modal * order.items[j].jumlah;
      portions += order.items[j].jumlah;
    }
  }

  ui_line('-');
  snprintf(row, sizeof row, "SELESAI HARI INI: %d pesanan  /  %lld porsi", completed,
      portions);
  ui_row(row);
  snprintf(row, sizeof row, "MASIH MENUNGGU : %d pesanan", pending);
  ui_row(row);
  ui_line('-');
  ui_amount("Pendapatan kotor", revenue);
  ui_amount("Total modal", cost);
  ui_line('=');
  ui_amount("Laba bersih", revenue - cost);
  ui_line('=');
  ui_amount("Pembayaran Cash", cash);
  ui_amount("Pembayaran Transfer", transfer);
  ui_line('-');
  ui_row("Hanya pesanan yang selesai hari ini yang masuk ke pendapatan.");
  ui_row("Laba = pendapatan - modal menu; belum termasuk biaya operasional.");
  ui_line('-');

  puts("\n  RINCIAN PESANAN SELESAI\n");
  if (completed == 0) {
    ui_line('-');
    ui_row("Belum ada pesanan yang selesai hari ini.");
    ui_line('-');
  }
  for (int i = 0; i < jumlah_order; i++) {
    if (orders[i].tenant_id == tenant_id && orders[i].status == SELESAI &&
        strcmp(orders[i].tanggal_selesai, today) == 0) {
      show_order(orders[i]);
    }
  }
}

void restock(int tenant_id) {
  show_menu(tenant_id, 1);
  int id, amount;
  if (!read_int("  > ID menu untuk tambah stok (0 kembali): ", 0, MAX_MENU, &id) ||
      id == 0) {
    return;
  }
  int index = menu_index(tenant_id, id);
  if (index < 0) {
    puts("ID menu tidak ditemukan.");
    return;
  }
  struct Menu menu = tenants[tenant_id].daftar_menu[index];
  if (menu.stok == MAX_STOCK) {
    puts("Stok sudah mencapai batas maksimum.");
    return;
  }
  if (!read_int("  > Tambahan stok (0 batal): ", 0, MAX_STOCK - menu.stok, &amount) ||
      amount == 0 || !confirm("  > Simpan tambahan stok? (Y/N): ")) {
    return;
  }
  tenants[tenant_id].daftar_menu[index].stok += amount;
  if (!storage_save()) {
    tenants[tenant_id].daftar_menu[index].stok -= amount;
  } else {
    puts("Stok berhasil ditambahkan.");
  }
}

void history(int tenant_id) {
  int found = 0;
  ui_header("RIWAYAT TRANSAKSI", tenants[tenant_id].nama_toko);

  for (int i = 0; i < jumlah_order; i++) {
    if (orders[i].tenant_id != tenant_id) {
      continue;
    }
    found = 1;
    show_order(orders[i]);
  }
  if (!found) {
    ui_line('-');
    ui_row("Belum ada transaksi.");
    ui_row("Pesanan dari pembeli akan muncul di sini setelah checkout.");
    ui_line('-');
  }
}

void dashboard(int tenant_id) {
  while (!input_ended) {
    char today[DATE_SIZE] = "-", row[160];
    int pending = 0, completed = 0;
    long long revenue = 0;
    current_date(today);
    for (int i = 0; i < jumlah_order; i++) {
      if (orders[i].tenant_id != tenant_id) {
        continue;
      }
      if (orders[i].status == MENUNGGU) {
        pending++;
      } else if (strcmp(orders[i].tanggal_selesai, today) == 0) {
        completed++;
        revenue += order_total(orders[i]);
      }
    }

    ui_header("DASHBOARD TENANT", tenants[tenant_id].nama_toko);
    ui_line('-');
    snprintf(row, sizeof row, "%s  |  MENUNGGU: %d  |  SELESAI HARI INI: %d", today,
        pending, completed);
    ui_row(row);
    ui_amount("Pendapatan hari ini", revenue);
    ui_line('-');
    ui_option(1, "Antrean pesanan", "Lihat dan selesaikan pesanan");
    ui_option(2, "Stok menu", "Cek fisik, cadangan, dan sisa");
    ui_option(3, "Laporan keuangan", "Pendapatan, modal, dan laba");
    ui_option(5, "Tambah stok", "Isi ulang menu yang tersedia");
    ui_option(6, "Riwayat transaksi", "Lihat seluruh pesanan");
    ui_line('-');
    ui_option(4, "Logout", "Kembali ke menu utama");
    ui_line('-');

    int choice;
    if (!read_int("\n  > Pilih menu: ", 1, 6, &choice)) {
      return;
    }
    switch (choice) {
      case 1:
        process_queue(tenant_id);
        break;
      case 2:
        show_menu(tenant_id, 1);
        break;
      case 3:
        report(tenant_id);
        break;
      case 4:
        return;
      case 5:
        restock(tenant_id);
        break;
      case 6:
        history(tenant_id);
        break;
    }
    wait_for_continue();
  }
}

void login(void) {
  ui_header("LOGIN TENANT", "Masuk untuk mengelola pesanan dan penjualan toko Anda.");
  ui_line('-');
  ui_row("Masukkan username dan password akun tenant.");
  ui_row("Ketik 0 pada username untuk kembali ke menu utama.");
  ui_line('-');
  putchar('\n');
  for (int attempt = 0; attempt < 3 && !input_ended; attempt++) {
    char username[30], password[30];
    if (!read_line("  Username: ", username, sizeof username) ||
        strcmp(username, "0") == 0) {
      return;
    }
    if (!read_password(password, sizeof password)) {
      return;
    }
    int tenant_id = -1;
    for (int i = 0; i < jumlah_tenant; i++) {
      if (strcmp(username, tenants[i].username) == 0 &&
          strcmp(password, tenants[i].password) == 0) {
        tenant_id = i;
      }
    }
    memset(password, 0, sizeof password);
    if (tenant_id >= 0) {

      dashboard(tenant_id);
      return;
    }
    printf("\n  [!] Username atau password salah. Sisa percobaan: %d\n\n", 2 - attempt);
  }
  if (!input_ended) {
    puts("\n  [!] Kembali ke menu utama setelah 3 percobaan gagal.");
    wait_for_continue();
  }
}

void display_main_menu(void) {
  ui_header("FOOD FESTIVAL MANAGEMENT SYSTEM",
      "Pesan makanan. Kelola antrean. Pantau penjualan.");
  ui_line('-');
  ui_row("MAU MASUK SEBAGAI APA?");
  ui_line('-');
  ui_option(1, "Pembeli", "Jelajahi menu tanpa login");
  ui_option(2, "Tenant", "Kelola toko dengan akun Anda");
  ui_option(3, "Keluar", "Tutup aplikasi");
  ui_line('-');
  putchar('\n');
  ui_line('-');
  ui_row("FINAL PROJECT  /  LAB ALGORITHM AND PROGRAMMING  /  2026");
  ui_row("Kelompok: 4  |  Kelas: LC20  |  Lab: BE20");
  ui_row("Developed by:");
  ui_row("Christian Immanuel Valerio - 3002750315");
  ui_row("Muhammad Haekal            - 3002738972");
  ui_row("Anthonio Handika Setiawan  - 3002750643");
  ui_line('-');
}

/* 6. Program utama: pilih peran lalu jalankan menu yang sesuai. */
int main(void) {
  if (!storage_init()) {
    return 1;
  }
  while (!input_ended) {
    display_main_menu();
    int choice;
    if (!read_int("  > Enter choice: ", 1, 3, &choice)) {
      break;
    }
    if (choice == 1) {
      buyer();
    } else if (choice == 2) {
      login();
    } else {
      break;
    }
  }
  if (input_ended) {
    puts("\nInput berakhir; keranjang yang belum checkout dibatalkan.");
  }
  puts("\n  Terima kasih telah menggunakan Food Festival Management System!\n");
  return 0;
}
