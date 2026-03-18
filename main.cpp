template <class T>
Vec<List<T>*> balanced_copy(Vec<List<T>*> v, size_t k) {
  Vec<List<T>*> res;
  res.data = nullptr;
  res.s = 0;
  res.cap = 0;

  if (k == 0) {
    return res;
  }

  size_t total = 0;
  for (size_t i = 0; i < v.s; ++i) {
    List<T>* curr = v.data[i];
    while (curr) {
      ++total;
      curr = curr->next;
    }
  }

  if (total == 0) {
    return res;
  }

  size_t lists_count = (total + k - 1) / k;
  List<T>** new_data = new List<T>*[lists_count];
  for (size_t i = 0; i < lists_count; ++i) {
    new_data[i] = nullptr;
  }

  size_t cur_list = 0;
  size_t cur_elem = 0;
  List<T>* tail = nullptr;

  try {
    for (size_t i = 0; i < v.s; ++i) {
      List<T>* curr = v.data[i];
      while (curr) {
        List<T>* node = new List<T>;
        try {
          node->val = curr->val;
        } catch (...) {
          delete node;
          throw;
        }
        node->next = nullptr;
        
        if (cur_elem == 0) {
          new_data[cur_list] = node;
          tail = node;
        } else {
          tail->next = node;
          tail = node;
        }

        ++cur_elem;
        if (cur_elem == k) {
          cur_elem = 0;
          ++cur_list;
        }
        
        curr = curr->next;
      }
    }
  } catch (...) {
    for (size_t i = 0; i < lists_count; ++i) {
      List<T>* head = new_data[i];
      while (head) {
        List<T>* next = head->next;
        delete head;
        head = next;
      }
    }
    delete[] new_data;
    throw;
  }

  res.data = new_data;
  res.s = lists_count;
  res.cap = lists_count;
  
  return res;
}
