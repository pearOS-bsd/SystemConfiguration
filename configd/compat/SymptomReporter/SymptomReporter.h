/* SymptomReporter (private framework, header not open): what report_symptoms.c calls.  Weak: the report is skipped when the framework is not there. */
#pragma once
#include <stdint.h>
typedef struct symptom_framework *symptom_framework_t;
typedef struct symptom *symptom_t;
typedef uint64_t symptom_ident_t;
symptom_framework_t symptom_framework_init(uint32_t, const char *) __attribute__((weak_import));
symptom_t symptom_new(symptom_framework_t, symptom_ident_t) __attribute__((weak_import));
int symptom_set_qualifier(symptom_t, uint64_t, int) __attribute__((weak_import));
int symptom_send(symptom_t) __attribute__((weak_import));
