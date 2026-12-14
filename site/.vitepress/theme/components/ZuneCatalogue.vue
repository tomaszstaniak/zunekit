<script setup lang="ts">
// The element list, grouped by use. Written pages link; listed entries are
// plain text, since their pages do not exist yet.
import { withBase } from 'vitepress'
import { data } from '../catalogue.data'

const label = { reviewed: 'Reviewed page', draft: 'Draft page', listed: 'Listed only' }
const pages = data.groups.flatMap((g) => g.entries).filter((e) => e.link).length
const listed = data.groups.flatMap((g) => g.entries).filter((e) => !e.link).length
</script>

<template>
  <div class="z-catalogue">
    <p class="z-catalogue-count">
      {{ pages }} {{ pages === 1 ? 'page' : 'pages' }} written, {{ listed }} elements listed so far.
    </p>
    <ul class="z-legend" aria-label="Status of an entry">
      <li><span class="z-status z-status-reviewed">Reviewed page</span> written and reviewed</li>
      <li><span class="z-status z-status-draft">Draft page</span> written, not yet reviewed</li>
      <li><span class="z-status z-status-listed">Listed only</span> no page yet; the classes are named</li>
    </ul>
    <section v-for="g in data.groups" :key="g.id" class="z-group">
      <h3 :id="`group-${g.id}`" tabindex="-1">
        {{ g.title }}
        <a class="header-anchor" :href="`#group-${g.id}`" :aria-label="`Permalink to ${g.title}`">&#8203;</a>
      </h3>
      <p v-if="g.description" class="z-group-description">{{ g.description }}</p>
      <ul class="z-entries">
        <li v-for="e in g.entries" :key="e.name" :class="['z-entry', `z-entry-${e.status}`]">
          <div class="z-entry-head">
            <a v-if="e.link" class="z-entry-name" :href="withBase(e.link + '.html')">{{ e.name }}</a>
            <span v-else class="z-entry-name">{{ e.name }}</span>
            <span :class="['z-status', `z-status-${e.status}`]">{{ label[e.status] }}</span>
          </div>
          <p v-if="e.summary" class="z-entry-summary">{{ e.summary }}</p>
          <p class="z-entry-classes">{{ e.classes }}</p>
        </li>
      </ul>
    </section>
    <p v-if="data.hidden" class="z-catalogue-hidden">{{ data.hidden }}</p>
  </div>
</template>
