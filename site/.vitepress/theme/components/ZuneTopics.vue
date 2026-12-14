<script setup lang="ts">
// The design topics, in order. Written pages link; the others are named so
// the reader knows what is coming, without a link to an empty page.
import { withBase } from 'vitepress'
import { data } from '../guidelines.data'

const label = { reviewed: 'Reviewed page', draft: 'Draft page', planned: 'Not written yet' }
</script>

<template>
  <ul class="z-entries z-topics">
    <li v-for="t in data" :key="t.name" :class="['z-entry', `z-entry-${t.status === 'planned' ? 'listed' : t.status}`]">
      <div class="z-entry-head">
        <a v-if="t.link" class="z-entry-name" :href="withBase(t.link + '.html')">{{ t.name }}</a>
        <span v-else class="z-entry-name">{{ t.name }}</span>
        <span :class="['z-status', `z-status-${t.status === 'planned' ? 'listed' : t.status}`]">{{ label[t.status] }}</span>
      </div>
      <p class="z-entry-summary">{{ t.about }}</p>
    </li>
  </ul>
</template>
