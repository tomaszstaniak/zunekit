import path from 'node:path'
import { readGuidelines, type Topic } from '../guidelines'

const srcDir = path.resolve(import.meta.dirname, '../../../docs/zune-ui-guide')

declare const data: Topic[]
export { data }

export default {
  watch: [path.join(srcDir, 'guidelines/*.md')],
  load: () => readGuidelines(srcDir),
}
