-load jv.so

_pass :=
_fail :=

define assert
$(if $(subst x$1,,x$2)$(subst x$2,,x$1),\
  $(info FAIL: $3)$(info   expected: [$2])$(info   actual:   [$1])$(eval _fail += x),\
  $(eval _pass += x))
endef

# =====================
# Constructors
# =====================

$(call assert,$(jv_null ),null,jv_null)
$(call assert,$(jv_true ),true,jv_true)
$(call assert,$(jv_false ),false,jv_false)
$(call assert,$(jv_array ),[],jv_array)
$(call assert,$(jv_object ),{},jv_object)
$(call assert,$(jv_number 42),42,jv_number int)
$(call assert,$(jv_number 3.14),3.14,jv_number float)
$(call assert,$(jv_number 0),0,jv_number zero)
$(call assert,$(jv_number -7),-7,jv_number negative)
$(call assert,$(jv_string hello),"hello",jv_string)
$(call assert,$(jv_string ),"",jv_string empty)

# =====================
# Type inspection
# =====================

$(call assert,$(jv_type null),null,jv_type null)
$(call assert,$(jv_type true),boolean,jv_type true)
$(call assert,$(jv_type false),boolean,jv_type false)
$(call assert,$(jv_type 42),number,jv_type number)
$(call assert,$(jv_type "hi"),string,jv_type string)
_t_arr := [1]
$(call assert,$(jv_type $(_t_arr)),array,jv_type array)
$(call assert,$(jv_type {}),object,jv_type object)

# =====================
# Array functions
# =====================

_a := [10,20,30]

# jv_array_get
$(call assert,$(jv_array_get $(_a),0),10,jv_array_get first)
$(call assert,$(jv_array_get $(_a),1),20,jv_array_get middle)
$(call assert,$(jv_array_get $(_a),2),30,jv_array_get last)

# jv_array_length
$(call assert,$(jv_array_length $(_a)),3,jv_array_length)
$(call assert,$(jv_array_length []),0,jv_array_length empty)

# jv_array_set
r := $(jv_array_set $(_a),1,99)
e := [10,99,30]
$(call assert,$(r),$(e),jv_array_set)

# jv_array_append
r := $(jv_array_append $(_a),40)
e := [10,20,30,40]
$(call assert,$(r),$(e),jv_array_append)

# jv_array_concat
_b := [40,50]
r := $(jv_array_concat $(_a),$(_b))
e := [10,20,30,40,50]
$(call assert,$(r),$(e),jv_array_concat)

# jv_array_concat with empty
r := $(jv_array_concat $(_a),[])
$(call assert,$(r),$(_a),jv_array_concat empty)

# jv_array_slice
r := $(jv_array_slice $(_a),0,2)
e := [10,20]
$(call assert,$(r),$(e),jv_array_slice 0:2)
r := $(jv_array_slice $(_a),1,3)
e := [20,30]
$(call assert,$(r),$(e),jv_array_slice 1:3)

# =====================
# Object functions
# =====================

_o := $(jv_object_set {},"a",1)
_o2 := $(jv_object_set $(_o),"b",2)

# jv_object_get
$(call assert,$(jv_object_get $(_o),"a"),1,jv_object_get)

# jv_object_has
$(call assert,$(jv_object_has $(_o),"a"),1,jv_object_has present)
$(call assert,$(jv_object_has $(_o),"z"),0,jv_object_has absent)

# jv_object_set
r := $(jv_object_set {},"x",42)
e := {"x":42}
$(call assert,$(r),$(e),jv_object_set)

# jv_object_delete
r := $(jv_object_delete $(_o2),"a")
e := {"b":2}
$(call assert,$(r),$(e),jv_object_delete)

# jv_object_merge
_o3 := $(jv_object_set {},"c",3)
r := $(jv_object_merge $(_o),$(_o3))
e := {"a":1,"c":3}
$(call assert,$(r),$(e),jv_object_merge)

# jv_object_merge_recursive
_inner1 := $(jv_object_set {},"x",1)
_outer1 := $(jv_object_set {},"n",$(_inner1))
_inner2 := $(jv_object_set {},"y",2)
_outer2 := $(jv_object_set {},"n",$(_inner2))
r := $(jv_object_merge_recursive $(_outer1),$(_outer2))
e := {"n":{"x":1,"y":2}}
$(call assert,$(r),$(e),jv_object_merge_recursive)

# jv_object_length
$(call assert,$(jv_object_length $(_o2)),2,jv_object_length)
$(call assert,$(jv_object_length {}),0,jv_object_length empty)

# =====================
# Equality
# =====================

$(call assert,$(jv_equal 1,1),1,jv_equal same)
$(call assert,$(jv_equal 1,2),0,jv_equal different)
$(call assert,$(jv_equal "a","a"),1,jv_equal strings)
$(call assert,$(jv_equal "a","b"),0,jv_equal strings different)
# jv_identical checks reference identity (struct memcmp), so separately
# parsed values are never identical even if equal
$(call assert,$(jv_identical 1,1),0,jv_identical parsed values)
$(call assert,$(jv_identical 1,2),0,jv_identical different)

# =====================
# Utility functions
# =====================

# jv_contains
$(call assert,$(jv_contains $(_o2),$(_o)),1,jv_contains true)
$(call assert,$(jv_contains $(_o),$(_o2)),0,jv_contains false)

# jv_get
$(call assert,$(jv_get $(_o),"a"),1,jv_get object)
$(call assert,$(jv_get $(_a),1),20,jv_get array)

# jv_has
$(call assert,$(jv_has $(_o),"a"),true,jv_has present)
$(call assert,$(jv_has $(_o),"z"),false,jv_has absent)
$(call assert,$(jv_has $(_a),0),true,jv_has array present)

# jv_getpath
_inner := $(jv_object_set {},"b",1)
_nested := $(jv_object_set {},"a",$(_inner))
_path := ["a","b"]
r := $(jv_getpath $(_nested),$(_path))
$(call assert,$(r),1,jv_getpath)

# jv_setpath
_sp := ["a","b"]
r := $(jv_setpath {},$(_sp),42)
e := {"a":{"b":42}}
$(call assert,$(r),$(e),jv_setpath)

# jv_set
r := $(jv_set $(_o),"a",99)
e := {"a":99}
$(call assert,$(r),$(e),jv_set)

# jv_delpaths
_dp := [["a"]]
r := $(jv_delpaths $(_o2),$(_dp))
e := {"b":2}
$(call assert,$(r),$(e),jv_delpaths)

# jv_keys
r := $(jv_keys $(_o2))
e := ["a","b"]
$(call assert,$(r),$(e),jv_keys)

# jv_keys_unsorted (test on single-key for determinism)
r := $(jv_keys_unsorted $(_o))
e := ["a"]
$(call assert,$(r),$(e),jv_keys_unsorted)

# jv_sort
_unsorted := [3,1,2]
r := $(jv_sort $(_unsorted),$(_unsorted))
e := [1,2,3]
$(call assert,$(r),$(e),jv_sort)

# jv_group
_g := [1,2,1,3]
r := $(jv_group $(_g),$(_g))
e := [[1,1],[2],[3]]
$(call assert,$(r),$(e),jv_group)

# jv_unique
r := $(jv_unique $(_g),$(_g))
e := [1,2,3]
$(call assert,$(r),$(e),jv_unique)

# =====================
# String functions
# =====================

r := $(jv_string_slice "hello",1,3)
$(call assert,$(r),"el",jv_string_slice)
r := $(jv_string_slice "hello",0,5)
$(call assert,$(r),"hello",jv_string_slice full)

# =====================
# Summary
# =====================

$(info )
$(info $(words $(_pass)) passed$(if $(_fail), $(words $(_fail)) failed))
$(if $(_fail),$(error Tests failed))

.PHONY: all
all: ; @true
