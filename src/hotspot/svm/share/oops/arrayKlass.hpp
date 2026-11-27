/*
 * Copyright (c) 1997, 2025, Oracle and/or its affiliates. All rights reserved.
 * DO NOT ALTER OR REMOVE COPYRIGHT NOTICES OR THIS FILE HEADER.
 *
 * This code is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License version 2 only, as
 * published by the Free Software Foundation.
 *
 * This code is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE.  See the GNU General Public License
 * version 2 for more details (a copy is included in the LICENSE file that
 * accompanied this code).
 *
 * You should have received a copy of the GNU General Public License version
 * 2 along with this work; if not, write to the Free Software Foundation,
 * Inc., 51 Franklin St, Fifth Floor, Boston, MA 02110-1301 USA.
 *
 * Please contact Oracle, 500 Oracle Parkway, Redwood Shores, CA 94065 USA
 * or visit www.oracle.com if you need additional information or have any
 * questions.
 *
 */

#ifndef SHARE_OOPS_ARRAYKLASS_HPP
#define SHARE_OOPS_ARRAYKLASS_HPP

#include "oops/klass.hpp"

// ArrayKlass is the abstract baseclass for all array classes


namespace svm_gc {

class ArrayKlass: public Klass {
 public:
  // offset of first element, including any padding for the sake of alignment
  int  base_offset_in_bytes() const    { return layout_helper_header_size(layout_helper()); }
  int  log2_element_size() const       { return layout_helper_log2_element_size(layout_helper()); }

  // size in words
  inline int object_size(int length)  const;

  inline jint max_length() const;

  int dimension() const {
    jubyte value = RawAccess<>::load_at((oop)this, SVMGlobalData::_offsets._dynamicHub._array_dimensions);
    return value;
  }

  static ArrayKlass* cast(Klass* k) {
    return const_cast<ArrayKlass*>(cast(const_cast<const Klass*>(k)));
  }

  static const ArrayKlass* cast(const Klass* k) {
    assert(k->is_array_klass(), "cast to ArrayKlass");
    return static_cast<const ArrayKlass*>(k);
  }
};


} // namespace svm_gc

#endif // SHARE_OOPS_ARRAYKLASS_HPP
