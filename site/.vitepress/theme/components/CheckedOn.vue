<script setup lang="ts">
// Status and verification systems of a catalogue page, from its frontmatter.
import { computed } from 'vue'
import { useData } from 'vitepress'

const { frontmatter } = useData()
const systems = computed(() => frontmatter.value.checked_on || [])
// YAML reads 2026-10-25 as a date; show it as written.
const day = (d: unknown) => String(d).replace(/^(\d{4}-\d\d-\d\d)T[\d:.]+Z$/, '$1')
</script>

<template>
  <details v-if="systems.length" class="z-checked">
    <summary>Test environments</summary>
    <dl class="z-systems">
      <div v-for="s in systems" :id="`system-${s.id}`" :key="s.id" class="z-system-card" tabindex="-1">
        <dt>{{ s.system }}</dt>
        <dd v-if="s.zune">{{ s.zune }}</dd>
        <dd v-if="s.setup">{{ s.setup }}</dd>
        <dd v-if="s.date">Tested {{ day(s.date) }}</dd>
      </div>
    </dl>
  </details>
</template>
