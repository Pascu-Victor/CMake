/* Copyright libuv project contributors. All rights reserved.
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to
 * deal in the Software without restriction, including without limitation the
 * rights to use, copy, modify, merge, publish, distribute, sublicense, and/or
 * sell copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in
 * all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING
 * FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS
 * IN THE SOFTWARE.
 */

#include "uv.h"
#include "internal.h"

#include <errno.h>
#include <limits.h>
#include <string.h>
#include <unistd.h>

int uv_exepath(char* buffer, size_t* size) {
  ssize_t copied;

  if (buffer == NULL || size == NULL || *size == 0)
    return UV_EINVAL;

  copied = readlink("/proc/self/exe", buffer, *size - 1);
  if (copied < 0)
    return UV__ERR(errno);

  buffer[copied] = '\0';
  *size = (size_t) copied;
  return 0;
}

int uv_resident_set_memory(size_t* rss) {
  if (rss == NULL)
    return UV_EINVAL;

  *rss = 0;
  return 0;
}

uint64_t uv_get_free_memory(void) {
  return 0;
}

uint64_t uv_get_total_memory(void) {
  return 0;
}

uint64_t uv_get_constrained_memory(void) {
  return 0;
}

uint64_t uv_get_available_memory(void) {
  return uv_get_free_memory();
}

int uv_uptime(double* uptime) {
  if (uptime == NULL)
    return UV_EINVAL;

  *uptime = 0;
  return UV_ENOSYS;
}

void uv_loadavg(double avg[3]) {
  avg[0] = 0;
  avg[1] = 0;
  avg[2] = 0;
}

int uv_cpu_info(uv_cpu_info_t** cpu_infos, int* count) {
  uv_cpu_info_t* info;

  if (cpu_infos == NULL || count == NULL)
    return UV_EINVAL;

  info = uv__calloc(1, sizeof(*info));
  if (info == NULL)
    return UV_ENOMEM;

  info->model = uv__strdup("wos");
  if (info->model == NULL) {
    uv__free(info);
    return UV_ENOMEM;
  }

  *cpu_infos = info;
  *count = 1;
  return 0;
}

int uv_interface_addresses(uv_interface_address_t** addresses, int* count) {
  if (addresses == NULL || count == NULL)
    return UV_EINVAL;

  *addresses = NULL;
  *count = 0;
  return 0;
}
