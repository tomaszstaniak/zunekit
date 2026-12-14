import DefaultTheme from 'vitepress/theme'
import type { Theme } from 'vitepress'
import CheckedOn from './components/CheckedOn.vue'
import ZuneCatalogue from './components/ZuneCatalogue.vue'
import ZuneTopics from './components/ZuneTopics.vue'
import './style.css'

export default {
  extends: DefaultTheme,
  enhanceApp({ app }) {
    app.component('ZuneCatalogue', ZuneCatalogue)
    app.component('ZuneTopics', ZuneTopics)
    app.component('CheckedOn', CheckedOn)
  },
} satisfies Theme
